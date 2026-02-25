#include <iostream>
#include <cmath>
#include <vector>
#include <complex>
#include <algorithm>

class LowPassFilter{
private:
    std::vector<double> coefficients;
    int order;
    double cutoffFreq;
    double sampleRate;
public:
    LowPassFilter(int order, double cutoffFreq,double sampleRate):order(order),cutoffFreq(cutoffFreq),sampleRate(sampleRate){
        designFilter();
    }
    void designFilter(){
        coefficients.clear();
        coefficients.resize(order+1);
        double normCutoffFreq = cutoffFreq / (sampleRate / 2.0); 
        double center=order/2.0;
        double sum = 0.0;
    
    
     for (int n = 0; n <= order; ++n) {
        double m = n - center;  // 
        
        if (std::abs(m) < 1e-10) {  // 
            // sinc(0) = 1
            coefficients[n] =  normCutoffFreq;
        } else {
            coefficients[n] = std::sin(2.0 * M_PI * normCutoffFreq * m) 
                            / (M_PI * m);
        }
        
        double window = 0.54 - 0.46 * std::cos(2.0 * M_PI * n / order);
        coefficients[n] *= window;
        
        sum += coefficients[n];
    }
    
   
     std::cout << "before guiyihua : " << sum << std::endl;
    
    
    if (std::abs(sum) > 1e-10) {
        for (double& c : coefficients) {
            c /= sum;
        }
        
    
        sum = 0.0;
        for (double c : coefficients) {
            sum += c;
        }
        std::cout << "after guiyihua : " << sum << " (expectation: 1.0)" << std::endl;
        
        if (std::abs(sum - 1.0) > 0.01) {
            std::cout << "Warning " << std::endl;
        }
    }

    std::cout << "Low-pass filter designed with order: " << order << " and cutoff frequency: " << cutoffFreq << " Hz" << std::endl;
      
    }
    std::vector<double> apply(const std::vector<double>& input){ //correlation
        std::vector<double>output(input.size(),0.0);
        for (size_t i=0;i<input.size();++i){
            double sum=0.0;
            for(int j=0;j<=order && i>= j; ++j){
                sum+=coefficients[j]*input[i-j];
             }
            output[i]=sum;
        }
        return output;
    }
    const std::vector<double>& getCoeffcients() const{
        return coefficients;
    }

};

std::vector<double> createSimpleSignal(){
    std::vector<double> signal(100,0.0);
     // 方法2：常数测试（最简单）
    for (int i = 0; i < 100; i++) {
        signal[i] = 1.0;  // 全是1
    }
    return signal;
}


void simpleAnalyze(const std::vector<double>& signal, const std::string& name) {
    std::cout << "\n=== " << name << " ===" << std::endl;
    std::cout << "signal size: " << signal.size() << " sample rate" << std::endl;
    
    // 显示前10个值
    std::cout << "first ten values: ";
    for (int i = 0; i < 10 && i < signal.size(); i++) {
        std::cout << signal[i] << " ";
    }
    std::cout << std::endl;
}
void debugFilter(const LowPassFilter& filter, const std::vector<double>& signal) {
    std::cout << "\n=== debug information ===" << std::endl;
    
    // 1. 检查滤波器系数
    auto& coeffs = filter.getCoeffcients();
    std::cout << " coefficients sum (around 1): ";
    double sum = 0.0;
    for (double c : coeffs) sum += c;
    std::cout << sum << std::endl;
    
    // 2. 检查系数的对称性（FIR滤波器应该对称）
    std::cout << "examine the duichen:" << std::endl;
    for (int i = 0; i < coeffs.size()/2; i++) {
        int j = coeffs.size() - 1 - i;
        double diff = std::abs(coeffs[i] - coeffs[j]);
        if (diff > 0.001) {
            std::cout << "  NO! coeff[" << i << "]=" << coeffs[i] 
                      << ", coeff[" << j << "]=" << coeffs[j] 
                      << ", differences" << diff << std::endl;
        }
    }
    
    // 3. 手动计算几个输出值
    std::cout << "\ncount by hand first three:" << std::endl;
    for (int i = 0; i < 3; i++) {
        double manual_sum = 0.0;
        for (int j = 0; j <= 20 && i >= j; j++) {  // order=20
            manual_sum += coeffs[j] * signal[i - j];
        }
        std::cout << "  cout[" << i << "] = " << manual_sum << std::endl;
    }
}

int main(){
    std::cout<<"FILTER test"<<std::endl;

     std::cout << "=== Special test ===" << std::endl;
    
    // 创建全是1的信号
    std::vector<double> constSignal(500, 1.0);
    
    // 创建滤波器
    LowPassFilter filter(200, 50, 8000);
    
    // 应用滤波器
    auto result = filter.apply(constSignal);
    
    // 分析结果
    std::cout << "\n const signal test" << std::endl;
    std::cout << " input first five: ";
    for (int i = 0; i < 5; i++) std::cout << constSignal[i] << " ";
    std::cout << std::endl;
    
    std::cout << "output first five: ";
    for (int i = 0; i < 5; i++) std::cout << result[i] << " ";
    std::cout << std::endl;
    
    std::cout << "\nexamine" << std::endl;
    // 对于常数信号，滤波器稳定后的输出应该接近1（因为系数和为1）
    std::cout << "output 300: " << result[300] << std::endl;
    std::cout << "it should be 1" << std::endl;
    
    if (std::abs(result[300] - 1.0) > 0.1) {
        std::cout << "Error" << std::endl;
    } else {
        std::cout << "Yes " << std::endl;
    }
    
    // 检查滤波器系数
    auto& coeffs = filter.getCoeffcients();
    std::cout << "\n info about coeeficients" << std::endl;
    std::cout << "size of coeff: " << coeffs.size() << std::endl;
    std::cout << "first five coeefis: ";
    for (int i = 0; i < 5 && i < coeffs.size(); i++) {
        std::cout << coeffs[i] << " ";
    }
    std::cout << std::endl;
    
    double coeff_sum = 0.0;
    for (double c : coeffs) coeff_sum += c;
    std::cout << "sum of coeff: " << coeff_sum << " should be 1" << std::endl;
    
    std::cout << "\n=== Test 2 sinc ===" << std::endl;

// 测试1：低频信号（应该保留）
{
    std::vector<double> lowFreqSignal;
    double f_low = 20.0;  // 20Hz，低于截止频率50Hz
    int signalLength = 1000; 

    for (int i = 0; i < signalLength; i++) {
        double t = i / 8000.0;
        lowFreqSignal.push_back(sin(2 * M_PI * f_low * t));
    }
    
    auto filteredLow = filter.apply(lowFreqSignal);
    
    // 比较稳定后的振幅
     
    std::cout << "\n (20Hz):" << std::endl;
    std::cout << "origin signal peak: " << lowFreqSignal[300] << std::endl;
    std::cout << "filtered signal peak: " << filteredLow[300] << std::endl;
    std::cout << "magnitude  / : " << filteredLow[300]/lowFreqSignal[300] << " should around 1" << std::endl;
}

// 测试2：高频信号（应该被衰减）
{
    std::vector<double> highFreqSignal;
    double f_high = 100.0;  // 100Hz，高于截止频率50Hz
     int signalLength = 1000;  
    for (int i = 0; i < signalLength; i++) {
        double t = i / 8000.0;
        highFreqSignal.push_back(sin(2 * M_PI * f_high * t));
    }
    
    auto filteredHigh = filter.apply(highFreqSignal);
    
    std::cout << "\n (100Hz):" << std::endl;
    std::cout << "origin signal peak: " << highFreqSignal[300] << std::endl;
    std::cout << "filtered signal peak: " << filteredHigh[300] << std::endl;
    std::cout << "magnitude / : " << filteredHigh[300]/highFreqSignal[300] << " should less than 1" << std::endl;
}

// 测试3：查看滤波器频率响应
std::cout << "\n=== test 3===" << std::endl;
auto& filterCoeffs = filter.getCoeffcients();  // 改名
int M = filterCoeffs.size();

// 计算几个频率点的响应
std::vector<double> testFreqs = {0, 20, 50, 100, 200};  // Hz

for (double freq : testFreqs) {
    double omega = 2 * M_PI * freq / 8000.0;
    
    double real_sum = 0.0;
    double imag_sum = 0.0;
    
    for (int n = 0; n < M; n++) {
        real_sum += filterCoeffs[n] * cos(omega * n);
        imag_sum += filterCoeffs[n] * sin(omega * n);
    }
    
    double magnitude = sqrt(real_sum*real_sum + imag_sum*imag_sum);
    
    std::cout << "frequency " << freq << " Hz:more = " << magnitude;
    
    if (magnitude > 1e-10) {
        std::cout << " (" << 20*log10(magnitude) << " dB)";
    } else {
        std::cout << " (< -200 dB)";
    }
    std::cout << std::endl;
   
} system("pause");
    return 0;
}