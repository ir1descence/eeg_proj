//
// Created by iridescent on 04.05.22.
//

#ifndef EEG_PROJ_FFT_SPECTRUM_H
#define EEG_PROJ_FFT_SPECTRUM_H

#include <glm/vec2.hpp>
#include <vector>

#include "fftw3.h"

class fft_spectrum {
public:
    fft_spectrum(int input_size);
    ~fft_spectrum();

    fft_spectrum(const fft_spectrum&) = delete;
    fft_spectrum& operator=(const fft_spectrum&) = delete;

    void updateData(double * data);
    std::vector<glm::vec2> getSpectrum();
    void setData(double * data);
    unsigned int get_output_size();

private:
    unsigned int input_size;
    unsigned int output_size;
    double* input_buffer = nullptr;
    fftw_complex* output_buffer = nullptr;
    int flags = FFTW_ESTIMATE;
    fftw_plan plan = nullptr;
};


#endif //EEG_PROJ_FFT_SPECTRUM_H
