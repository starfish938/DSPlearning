#include <iostream>
#include <vector>
#include <cstdio>
#include <cstdint>
#include <cmath>
#include <cstring>

// 简单的WAV文件头结构
struct WavHeader {
    // RIFF头
    char riff[4];           // "RIFF"
    uint32_t fileSize;      // 文件大小-8
    char wave[4];           // "WAVE"
    
    // fmt子块
    char fmt[4];            // "fmt "
    uint32_t fmtSize;       // fmt块大小（16 for PCM）
    uint16_t audioFormat;   // 1 for PCM
    uint16_t numChannels;   // 声道数
    uint32_t sampleRate;    // 采样率
    uint32_t byteRate;      // 每秒字节数 = sampleRate * numChannels * bitsPerSample/8
    uint16_t blockAlign;    // 每样本字节数 = numChannels * bitsPerSample/8
    uint16_t bitsPerSample; // 位深度
    
    // data子块
    char data[4];           // "data"
    uint32_t dataSize;      // 数据大小
};

bool readWavFile(const char* filename, std::vector<float>& audioData, 
                 uint32_t& sampleRate, uint16_t& numChannels) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        std::cerr << "CANNOT OPEN FILE: " << filename << std::endl;
        return false;
    }
    
    // 读取WAV头
    WavHeader header;
    fread(&header, sizeof(header), 1, file);
    
    // 验证是否为WAV文件
    if (memcmp(header.riff, "RIFF", 4) != 0 || 
        memcmp(header.wave, "WAVE", 4) != 0) {
        std::cerr << "Invalid wav" << std::endl;
        fclose(file);
        return false;
    }
    
    sampleRate = header.sampleRate;
    numChannels = header.numChannels;
    
    std::cout << "file information:" << std::endl;
    std::cout << "  sampling rate: " << sampleRate << " Hz" << std::endl;
    std::cout << "  channels : " << numChannels << std::endl;
    std::cout << "  bitspersample: " << header.bitsPerSample << " bit" << std::endl;
    std::cout << "  datasize: " << header.dataSize << " bite" << std::endl;
    
    // 读取音频数据（假设是16位PCM）
    int numSamples = header.dataSize / (header.bitsPerSample / 8);
    std::vector<int16_t> rawData(numSamples);
    fread(rawData.data(), 1, header.dataSize, file);
    
    // 转换为float（范围-1.0到1.0）
    audioData.resize(numSamples);
    for (int i = 0; i < numSamples; i++) {
        audioData[i] = rawData[i] / 32768.0f;
    }
    
    fclose(file);
    return true;
}

int main() {
    std::cout << "=== WAVfile READ TEST ===" << std::endl;
    
    std::vector<float> audioData;
    uint32_t sampleRate;
    uint16_t numChannels;
    
    // 读取WAV文件
    if (readWavFile("../audio/120_filtered.wav", audioData, sampleRate, numChannels)) {
        std::cout << "Read success!" << std::endl;
        std::cout << " all data.size: " << audioData.size() << std::endl;
        std::cout << "time: " << audioData.size() / (double)sampleRate << " s" << std::endl;
        
        // 如果是立体声，转换为单声道
        if (numChannels == 2) {
            std::cout << "stero to single channel..." << std::endl;
            std::vector<float> monoData(audioData.size() / 2);
            for (size_t i = 0; i < monoData.size(); i++) {
                monoData[i] = (audioData[i*2] + audioData[i*2+1]) / 2.0f;
            }
            audioData = monoData;
        }
        
        // 打印前10个样本的值
        std::cout << "\nfirst ten: " << std::endl;
        for (int i = 0; i < 10 && i < audioData.size(); i++) {
            std::cout << "  [" << i << "] = " << audioData[i] << std::endl;
        }
        
        // 计算一些统计信息
        float maxVal = 0, minVal = 0, sum = 0;
        for (float val : audioData) {
            if (val > maxVal) maxVal = val;
            if (val < minVal) minVal = val;
            sum += val * val;
        }
        float rms = sqrt(sum / audioData.size());
        
        std::cout << "\ninformation: " << std::endl;
        std::cout << "  max: " << maxVal << std::endl;
        std::cout << "  min: " << minVal << std::endl;
        std::cout << "  RMS: " << rms << std::endl;
    }
    
    return 0;
}