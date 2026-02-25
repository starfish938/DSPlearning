#include <iostream>
#include <vector>
#include <cmath>
#include <complex>
#include <algorithm>
#include "C:\Users\Magewell\Desktop\EE\DSP\lib\aquila\aquila\source\WaveFile.h"
#include "C:\Users\Magewell\Desktop\EE\DSP\lib\aquila\aquila\transform\FftFactory.h"
#include "C:\Users\Magewell\Desktop\EE\DSP\lib\aquila\aquila\tools\TextPlot.h"

class LowPassFilter{
private:
    std::vector<double> coefficients;
    int order;
    double cutoffFreq;
    double sampleRate;
public:
    LowPassFilter(int order, double cutoffFreq, double sampleRate):order(order),cutoffFreq(cutoffFreq),sampleRate(sampleRate){
        designFilter();
    }
    void designFilter(){
        coefficients.clear();
        coefficients.resize(order + 1);
        double normCutoffFreq = cutoffFreq / sampleRate * 2.0 ; 
        double center = order / 2.0;
        double sum = 0.0;
    
    
     for (int n = 0; n <= order; ++n) {
        double m = n - center;  // 
        
        if (std::abs(m) < 1e-10) {  // 
            // sinc(0) = 1
            coefficients[n] = 2.0 * normCutoffFreq;
        } else {
            coefficients[n] = std::sin(2.0 * M_PI * (cutoffFreq/sampleRate ) * m) 
                            / (M_PI * m);
        }
        
        double window = 0.54 - 0.46 * std::cos(2.0 * M_PI * n / order);
        coefficients[n] *= window;
        
        
    }
        
        for (double c : coefficients) {
            sum += c;
        }
        
        if (std::abs(sum) > 1e-10) {
        for (double& c : coefficients) {
            c /= sum;
        }
        std::cout<<"after guiyihua : "<<sum<<" (expectation: 1.0)"<<std::endl;
       
    }

    std::cout<<"Low-pass filter designed with order: "<<order<<" and cutoff frequency: "<<cutoffFreq<<" Hz"<<std::endl;
      
    }
    std::vector<double> apply(const std::vector<double>& input){ //correlation
        std::vector<double> output(input.size(), 0.0);
        for (size_t i = 0; i < input.size(); ++i){
            double sum = 0.0;
            for(int j = 0; j <= order && i >= j; ++j){
                sum += coefficients[j] * input[i-j];
             }
            output[i] = sum;
        }
        return output;
    }
    const std::vector<double>& getCoeffcients() const{
        return coefficients;
    }

};

void analyzeFrequency(const std::vector<double>& signal, const std::string& title, int sampleRate){
    std::cout<<"\n=="<<title<<" frequency analysis==="<<std::endl;
    auto fft = Aquila::FftFactory::getFft(4096);
    Aquila::SignalSource source(signal);
    auto spectrum = fft->fft(source.toArray());
    std::cout<<"First 40 frequency magnitude "<<std::endl;
    for(int i = 0; i < 40 && i < spectrum.size() / 2; ++i){
        double freq = i * sampleRate / spectrum.size();
        double magnitude = std::abs(spectrum[i]);
        std::cout<<" "<<freq<<" Hz: "<<magnitude<<std::endl;
    }
}

void saveFilterAudio(const std::vector<double> signal, const std::string& filename, unsigned int sampleRate){
    try{
        Aquila::SignalSource filteredSource(signal,sampleRate);
        Aquila::WaveFile::save(filteredSource,filename);
        std::cout<<"after filtered audio: "<<filename<<std::endl;
        std::cout<<"Time: "<<signal.size() / static_cast<double>(sampleRate) <<std::endl;
    }catch (const std::exception& e){
        std::cerr<<"Error for save audio"<<e.what()<<std::endl;
    }
}

int main(){
    std::cout<<"===C++audio signal filter project launch==="<<std::endl;

    try{
        Aquila::WaveFile wav("../audio/120.wav");
        double sampleRate = wav.getSampleFrequency();
        std::cout<<"loading successful"<<std::endl;
        std::cout<<"sampling rate: "<<wav.getSampleFrequency()<<std::endl;
        std::cout<<" count "<<wav.getSamplesCount()<<std::endl;
        std::cout<<" time "<<wav.getAudioLength()<<"ms "<<std::endl;

        std::size_t testSamples = wav.getSamplesCount();
        std::vector<double> originalSignal;
        for(size_t i = 0; i < testSamples; i++){
            originalSignal.push_back(wav.sample(i));
        }
        std::cout<<"extract "<<testSamples<<"s samping points for test"<<std::endl;
       
        //analyzeFrequency(originalSignal,"original signal",wav.getSampleFrequency());
        
        std::cout<<"\n==apply lowpass filter==="<<std::endl;
        LowPassFilter filter(100, 300, sampleRate);
        auto filteredSignal = filter.apply(originalSignal);
        std::cout<<"finish filter, the length of output signal is: "<<filteredSignal.size()<<std::endl;
        //analyzeFrequency(filteredSignal,"filteredSignal",wav.getSampleFrequency());
        
        saveFilterAudio(filteredSignal, "../audio/120_filtered.wav", sampleRate);
        
    }catch (const std::exception& e){
        std::cerr<<"ERROR: "<<e.what()<<std::endl;
        return 1;
    }
    system("pause");
    return 0;
}