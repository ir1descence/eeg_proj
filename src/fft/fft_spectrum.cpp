//
// Created by iridescent on 04.05.22.
//

#include <algorithm>
#include <cmath>
#include <new>
#include <stdexcept>

#include "fft_spectrum.h"


fft_spectrum::fft_spectrum(int input_size) {
    if (input_size <= 0) {
        throw std::invalid_argument("FFT input size must be positive");
    }

    this->input_size = static_cast<unsigned int>(input_size);
    this->output_size = this->input_size / 2 + 1;
    output_buffer = static_cast<fftw_complex*>(fftw_malloc(output_size * sizeof(fftw_complex)));
    input_buffer = static_cast<double*>(fftw_malloc(this->input_size * sizeof(double)));
    if (input_buffer == nullptr || output_buffer == nullptr) {
        fftw_free(input_buffer);
        fftw_free(output_buffer);
        input_buffer = nullptr;
        output_buffer = nullptr;
        throw std::bad_alloc();
    }

    plan = fftw_plan_dft_r2c_1d(static_cast<int>(this->input_size),
                                input_buffer,
                                output_buffer,
                                flags);
    if (plan == nullptr) {
        fftw_free(input_buffer);
        fftw_free(output_buffer);
        input_buffer = nullptr;
        output_buffer = nullptr;
        throw std::runtime_error("Failed to create FFTW plan");
    }
}

void fft_spectrum::updateData(double * data) {
    if (data == nullptr) {
        throw std::invalid_argument("FFT input data must not be null");
    }

    std::copy_n(data, input_size, input_buffer);
    fftw_execute(plan);
}

void fft_spectrum::setData(double * data) {
    updateData(data);
}


std::vector<glm::vec2> fft_spectrum::getSpectrum() {
    std::vector<glm::vec2> res(output_size, {0,0});
    for (unsigned int i = 0; i < output_size; i++) {
        res[i][0] = static_cast<float>(i);
        res[i][1] = std::sqrt(output_buffer[i][0]*output_buffer[i][0]+ output_buffer[i][1]*output_buffer[i][1]);
    }
    return res;
}


fft_spectrum::~fft_spectrum() {
    if (plan != nullptr) {
        fftw_destroy_plan(plan);
    }
    fftw_free(input_buffer);
    fftw_free(output_buffer);
}

unsigned int fft_spectrum::get_output_size() {
    return output_size;
}
