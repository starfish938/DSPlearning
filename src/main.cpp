#include <iostream>
#include <fstream>
#include <string>

#include "C:\Users\Magewell\Desktop\EE\DSP\lib\aquila\aquila\source\WaveFile.h"


int main() {
    std::cout << "=== Aquila test ===" << std::endl;
    std::string filename = "../audio/test3.wav"; 
    std::ifstream fileTest(filename);
    if (!fileTest.is_open()) {
        std::cerr << "error " << filename << " dont exist" << std::endl;
        return 1;
    }
    fileTest.close();
    std::cout << "exist! " << filename << std::endl;
    
    // 2. 检查文件大小
    fileTest.open(filename, std::ios::binary | std::ios::ate);
    std::streamsize fileSize = fileTest.tellg();
    fileTest.close();
    
    if (fileSize < 44) {  // WAV文件头至少44字节
        std::cerr << "error: too small" << fileSize << "type not valid" << std::endl;
        return 1;
    }
    std::cout << "size " << fileSize << " type" << std::endl;
    
    // 3. 现在用Aquila打开
    try {
        Aquila::WaveFile wav(filename);
        
        std::cout << "\nwav:" << std::endl;
        std::cout << "   sample rate " << wav.getSampleFrequency() << " Hz" << std::endl;
        
        // 验证采样率合理性
        double fs = wav.getSampleFrequency();
        if (fs < 8000 || fs > 192000) {
            std::cerr << "error " << fs << " Hz may not good!" << std::endl;
        } else {
            std::cout << "good! (" << fs << " Hz)" << std::endl;
        }
        
        std::cout << "   sample count" << wav.getSamplesCount() << std::endl;
        std::cout << "   time" << wav.getAudioLength() << " msec" << std::endl;
        std::cout << "   getChannelsNum  "<<wav.getChannelsNum()<<std::endl;
        std::cout << "bits per sample : " << wav.getBitsPerSample() << " bit" << std::endl;
        
        // 4. 验证数据
        if (wav.getSamplesCount() == 0) {
            std::cerr << "error with 0 sample point"<<std::endl;
            return 1;
        }
        
        std::cout << "\nSUCCESS!" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Aquila error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;

}