#ifndef VAD_H
#define VAD_H

#include <vector>
#include <cmath>
#include <iostream>
#include <complex>

class VAD {
private:
    // 参数
    int sampleRate;
    int frameSize;      // 每帧样本数
    int hopSize;        // 帧移
    
    // 特征
    std::vector<double> energy;      // 短时能量
    std::vector<double> zcr;         // 过零率
    std::vector<double> spectralEntropy;  // 谱熵（需要FFT）
    
    // 状态机
    enum State {
        SILENCE,
        POSSIBLE_SPEECH,
        SPEECH,
        POSSIBLE_SILENCE
    };
    
    State currentState;
    int counter;
    
    // 阈值
    double energyThresholdLow;
    double energyThresholdHigh;
    double zcrThreshold;
    
    // 参数设置
    const int SPEECH_CONFIRM_FRAMES = 3;    // 确认语音需要的连续帧数
    const int SILENCE_CONFIRM_FRAMES = 5;   // 确认静音需要的连续帧数

    double noiseLogEnergy;
    double noiseEntropy;
    const double alpha = 0.95; //噪声平滑系数
    const double snrThreshold = 6.0;  // 6 dB
    double entropyThreshold;
    
public:
    std::vector<double> hamming;
    

    VAD(int sr = 16000, int frameMs = 20) 
        : sampleRate(sr)
        , frameSize(sr * frameMs / 1000)
        , hopSize(frameSize / 2)  // 50% overlap
        , currentState(SILENCE)
        , counter(0)
        , noiseLogEnergy(-100.0)
        , noiseEntropy(10.0)
        , entropyThreshold(12.0) {
                hamming.resize(frameSize);
                for (int i = 0; i < frameSize; ++i) {
                hamming[i] = 0.54 - 0.46 * cos(2 * M_PI * i / (frameSize - 1));
    }
    }
    
    // 分帧
    std::vector<std::vector<double>> frameAudio(const std::vector<double>& audio) {
        std::vector<std::vector<double>> frames;
        for (size_t i = 0; i + frameSize <= audio.size(); i += hopSize) {
            std::vector<double> frame(audio.begin() + i, 
                                     audio.begin() + i + frameSize);
            //加hamming窗
            for(int j = 0; j < frameSize; j++){
                frame[j] *= hamming[j];
            }
            frames.push_back(frame);
        }
        return frames;
    }
    
    // 计算短时能量
    double computeEnergy(const std::vector<double>& frame) {
        double sum = 0.0;
        for (double sample : frame) {
            sum += sample * sample;
        }
        double energy = sum / frame.size();
        return 10.0 * log10(energy + 1e-10);  // 改为log能量，更稳定
    }
    
    // 计算过零率
    double computeZCR(const std::vector<double>& frame) {
        int zcr = 0;
        for (size_t i = 1; i < frame.size(); i++) {
            if ((frame[i-1] >= 0 && frame[i] < 0) || 
                (frame[i-1] < 0 && frame[i] >= 0)) {
                zcr++;
            }
        }
        return static_cast<double>(zcr) / frame.size();
    }
    
    // 计算谱熵（需要FFT）
    double computeSpectralEntropy(const std::vector<double>& frame) {
        // 先用简单的代替，后面再实现
        std::vector<std::complex<double>> spectrum(frameSize);

    // 简化：直接 DFT（实际应换 FFT）
        for (int k = 0; k < frameSize; ++k) {
            std::complex<double> sum(0, 0);
            for (int n = 0; n < frameSize; ++n) {
                double angle = -2 * M_PI * k * n / frameSize;
                sum += frame[n] * std::complex<double>(cos(angle), sin(angle));
            }
            spectrum[k] = sum;
        }

    // 计算功率谱
        std::vector<double> power(frameSize);
        double total = 0.0;
        for (int k = 0; k < frameSize; ++k) {
            power[k] = std::norm(spectrum[k]);
            total += power[k];
        }

    // 归一化
        double entropy = 0.0;
        for (int k = 0; k < frameSize; ++k) {
            double p = power[k] / (total + 1e-12);
            if (p > 0)
                entropy -= p * log(p);
        }

        return entropy;
    }
    
    // 训练阈值（用前几帧估计噪声）
    void estimateThresholds(const std::vector<std::vector<double>>& frames, 
                           int noiseFrames = 10) {
        double sumEnergy = 0;
        double sumZCR = 0;
        
        int n = std::min(noiseFrames, (int)frames.size());
        for (int i = 0; i < n; i++) {
            sumEnergy += computeEnergy(frames[i]);
            sumZCR += computeZCR(frames[i]);
        }
        
        double meanEnergy = sumEnergy / n;
        double meanZCR = sumZCR / n;
        
        // 设置阈值：噪声均值 * 系数
        energyThresholdLow = meanEnergy * 2;    // 低门限
        energyThresholdHigh = meanEnergy * 4;   // 高门限
        zcrThreshold = meanZCR * 1.5;
    }
    
    // VAD判决（返回每帧是否为语音）
    std::vector<bool> detect(const std::vector<double>& audio) {
        
        // 1. 分帧
        auto frames = frameAudio(audio);
        if (frames.empty()) return {};
        
        // 2. 估计阈值（用前10帧）
        estimateThresholds(frames, 10);
        
        // 3. 对每一帧做判决
        std::vector<bool> decisions(frames.size(), false);
        currentState = SILENCE;
        counter = 0;
        
        for (size_t i = 0; i < frames.size(); i++) {
            double logEnergy = computeEnergy(frames[i]);
            double z = computeZCR(frames[i]);
            
            double entropy = computeSpectralEntropy(frames[i]);
            // 只在 SILENCE 状态更新噪声
            if (currentState == SILENCE) {
                noiseLogEnergy = alpha * noiseLogEnergy +
                                (1 - alpha) * logEnergy;
            }

            // 计算 SNR
            double snr = logEnergy - noiseLogEnergy;

            // 候选判决
            bool isSpeechCandidate = (snr > snrThreshold)&&(entropy < noiseEntropy * 1.2);

            switch (currentState) {
                case SILENCE:
                    if (isSpeechCandidate) {
                        currentState = POSSIBLE_SPEECH;
                        counter = 1;
                    }
                    break;
                    
                case POSSIBLE_SPEECH:
                    if (isSpeechCandidate) {
                        counter++;
                        if (counter >= SPEECH_CONFIRM_FRAMES) {
                            currentState = SPEECH;
                            // 把这连续几帧都标为语音
                            for (int j = 0; j < counter; j++) {
                                decisions[i - j] = true;
                            }
                        }
                    } else {
                        currentState = SILENCE;
                        counter = 0;
                    }
                    break;
                    
                case SPEECH:
                    decisions[i] = true;
                    if (!isSpeechCandidate) {
                        currentState = POSSIBLE_SILENCE;
                        counter = 1;
                    }
                    break;
                    
                case POSSIBLE_SILENCE:
                    decisions[i] = true;  // 暂时还认为是语音
                    if (isSpeechCandidate) {
                        currentState = SPEECH;
                        counter = 0;
                    } else {
                        counter++;
                        if (counter >= SILENCE_CONFIRM_FRAMES) {
                            currentState = SILENCE;
                            // 修正最后几帧
                            for (int j = 0; j < counter; j++) {
                                decisions[i - j] = false;
                            }
                        }
                    }
                    break;
            }
            std::cout << i
          << " logE: " << logEnergy
          << " noise: " << noiseLogEnergy
          << " snr: " << snr
          << std::endl;
        }
        
        return decisions;
    }
    
    // 打印VAD结果
    void printVADResult(const std::vector<bool>& vad, int width = 80) {
        for (int i = 0; i < width; i++) {
            int frameIdx = i * vad.size() / width;
            if (vad[frameIdx]) {
                std::cout << "1";  // 语音
            } else {
                std::cout << "0";  // 静音
            }
        }
        std::cout << std::endl;
    }
};

#endif