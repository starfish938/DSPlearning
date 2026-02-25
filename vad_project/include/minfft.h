#ifndef MINFFT_H
#define MINFFT_H

#include <cmath>
#include <vector>

// mini FFT
class MinFFT {
private:
    int n;
    std::vector<double> cosTable;
    std::vector<double> sinTable;
    
public:
    MinFFT(int nfft) : n(nfft) {
        // 预计算旋转因子
        cosTable.resize(n/2);  //分配空间
        sinTable.resize(n/2);
        for (int i = 0; i < n/2; i++) {
            double angle = -2 * M_PI * i / n;  
            cosTable[i] = cos(angle);  //存储cos  
            sinTable[i] = sin(angle);
        }
    }
    
    // 简单的实数FFT (输入实数，输出实部和虚部)
    void rfft(const double* in, double* out_re, double* out_im) {
        // 这里实现基2时间抽取FFT
        // 为了简单，先用DFT，后面可以优化
        for (int k = 0; k < n/2 + 1; k++) {
            out_re[k] = 0;
            out_im[k] = 0;
            for (int t = 0; t < n; t++) {
                double angle = -2 * M_PI * k * t / n;
                out_re[k] += in[t] * cos(angle); 
                out_im[k] += in[t] * sin(angle);
            }
        }
    }
    
    // 计算幅度谱
    void magnitude(const double* in, double* mag) {
        std::vector<double> re(n/2+1), im(n/2+1);
        rfft(in, re.data(), im.data());
        for (int i = 0; i < n/2+1; i++) {
            mag[i] = sqrt(re[i]*re[i] + im[i]*im[i]);
        }
    }
};

#endif