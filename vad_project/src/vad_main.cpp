#include <iostream>
#include <vector>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include "../include/vad.h"


// WAV文件头（复用之前的）
struct WavHeader {
    char riff[4];
    uint32_t fileSize;
    char wave[4];
    char fmt[4];
    uint32_t fmtSize;
    uint16_t audioFormat;
    uint16_t numChannels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
    char data[4];
    uint32_t dataSize;
};

bool readWavFile(const char* filename, std::vector<double>& audioData, 
                 uint32_t& sampleRate) {
    FILE* file = fopen(filename, "rb");
    if (!file) return false;
    
    WavHeader header;
    fread(&header, sizeof(header), 1, file);
    
    if (memcmp(header.riff, "RIFF", 4) != 0 || 
        memcmp(header.wave, "WAVE", 4) != 0) {
        fclose(file);
        return false;
    }
    
    sampleRate = header.sampleRate;
    int numSamples = header.dataSize / (header.bitsPerSample / 8);
    
    if (header.bitsPerSample == 16) {
        std::vector<int16_t> raw(numSamples);
        fread(raw.data(), 1, header.dataSize, file);
        
        audioData.resize(numSamples);
        for (int i = 0; i < numSamples; i++) {
            audioData[i] = raw[i] / 32768.0;
        }
    }
    
    // 如果是立体声，转单声道
    if (header.numChannels == 2) {
        std::vector<double> mono(numSamples / 2);
        for (size_t i = 0; i < mono.size(); i++) {
            mono[i] = (audioData[i*2] + audioData[i*2+1]) / 2.0;
        }
        audioData = mono;
    }
    
    fclose(file);
    return true;
}


int main(int argc, char* argv[]) {
    std::cout << "===  (VAD) ===" << std::endl;
    
    // 获取文件名
    const char* filename = (argc > 1) ? argv[1] : "../audio/test.wav";
    
    // 读取音频
    std::vector<double> audio;
    uint32_t sampleRate;
    
    if (!readWavFile(filename, audio, sampleRate)) {
        std::cerr << "CANNOTread file: " << filename << std::endl;
        return -1;
    }
    
    std::cout << "wav information:" << std::endl;
    std::cout << "sampling rate: " << sampleRate << " Hz" << std::endl;
    std::cout << "time: " << audio.size() / (double)sampleRate << " s" << std::endl;
    std::cout << "audio.size " << audio.size() << std::endl;
    
    // 创建VAD实例
    VAD vad(sampleRate, 20);  // 20ms帧长
    
    // 执行VAD检测
    std::cout << "\n checking audio..." << std::endl;
    auto decisions = vad.detect(audio);
    
    // 统计
    int speechFrames = 0;
    for (bool b : decisions) {
        if (b) speechFrames++;
    }

    
    
    double speechTime = speechFrames * 10 / 1000.0;  // 每帧20ms
    double totalTime = audio.size() / (double)sampleRate;
    
    std::cout << "Finish!" << std::endl;
    std::cout << "all zhenshu: " << decisions.size() << std::endl;
    std::cout << "speech zhen: " << speechFrames << " (" 
              << (speechFrames * 100.0 / decisions.size()) << "%)" << std::endl;
    std::cout << "speech time: " << speechTime << " s / " << totalTime << " s" << std::endl;
    
    // 可视化
    std::cout << "\nVADresults seen:" << std::endl;
    vad.printVADResult(decisions);
    std::cout << " 0 = mute  1= speech" << std::endl;
    
    return 0;
}