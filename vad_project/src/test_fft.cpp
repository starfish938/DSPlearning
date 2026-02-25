#include <iostream>
#include <vector>
#include <cmath>
#include "../include/minfft.h"

int main(){
    std::cout<<"===EasyFFT Test==="<<std::endl;
    
    const int N = 256;
    std::vector<double> input(N);
    std::vector<double> mag(N/2+1);
    
    // 生成测试信号：50Hz和120Hz混合
    for (int i = 0; i < N; i++) {
        double t = i / 1000.0;
        input[i] = sin(2 * M_PI * 50 * t) + 0.5 * sin(2 * M_PI * 120 * t);
    }
    
    // 执行FFT
    MinFFT fft(N);
    fft.magnitude(input.data(), mag.data());
    
    // 打印结果
    std::cout << "frequency\tamplitude" << std::endl;
    for (int i = 0; i < 50; i++) {
        double freq = i * 1000.0 / N;
        std::cout << freq << " Hz\t" << mag[i] << std::endl;
    }
    
    return 0;
  
    
}