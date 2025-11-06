#include "fir.h"
#include <stdio.h>
#include<ap_fixed.h>
#include <ap_int.h>

#define N_COEFF 51
#define N_COEFF_2 26
#define SIGNAL_SIZE 256

void fir_shift_register_accel(input_data_t signal_real[SIGNAL_SIZE], input_data_t signal_imag[SIGNAL_SIZE],hw_out_t hw_out_real[SIGNAL_SIZE], hw_out_t hw_out_imag[SIGNAL_SIZE])
{
    coef_reg_t  coeff[N_COEFF]={30, 89, -81, 120, -447, -569, 251, -215, 252, -200, 455, 11, 554, 292, 572, 680, 403, 1122, -34, 1566, -897, 1946, -2697, 2202, -10159, -14092, 10159, 2202, 2697, 1946, 897, 1566, 34, 1122, -403, 680, -572, 292, -554, 11, -455, -200, -252, -215, -251, -569, 447, 120, 81, 89, -30};

    input_data_t shift_reg_imag[N_COEFF];
    input_data_t shift_reg_real[N_COEFF];

#pragma HLS ARRAY_PARTITION variable=shift_reg_real complete dim=0
#pragma HLS ARRAY_PARTITION variable=shift_reg_imag complete dim=0
#pragma HLS ARRAY_PARTITION variable=coeff complete dim=0

    init_loop:
    for (int i = 0; i < N_COEFF-1; i++) {
#pragma HLS UNROLL
        shift_reg_real[i] = 0;
        shift_reg_imag[i] = 0;
    }

    outer_loop:
    for (int j = 0; j < SIGNAL_SIZE; j++) {
#pragma HLS PIPELINE
        acc_t acc_real = 0;
        acc_t acc_imag = 0;
        input_data_t x_real = signal_real[j];
        input_data_t x_imag = signal_imag[j];

        shift_loop:
        for (int i = N_COEFF-1; i >= 1; --i) {
#pragma HLS UNROLL
            shift_reg_real[i] = shift_reg_real[i - 1];
            shift_reg_imag[i] = shift_reg_imag[i - 1];
        }

        shift_reg_real[0] = x_real;
        shift_reg_imag[0] = x_imag;

        acc_real += shift_reg_real[N_COEFF_2 - 1] * coeff[N_COEFF_2 - 1];
        acc_imag += shift_reg_imag[N_COEFF_2 - 1] * coeff[N_COEFF_2 - 1];

        additonal_loop:
        for (int i = N_COEFF_2 + 1; i < N_COEFF - 1; i += 2) {
#pragma HLS UNROLL
            acc_real -= (shift_reg_imag[i - 1] - shift_reg_imag[2 * N_COEFF_2 - i - 1]) * coeff[i - 1];
            acc_imag += (shift_reg_real[i - 1] - shift_reg_real[2 * N_COEFF_2 - i - 1]) * coeff[i - 1];
            acc_imag += (shift_reg_imag[i] + shift_reg_imag[2 * N_COEFF_2 - i - 2]) * coeff[i];
            acc_real += (shift_reg_real[i] + shift_reg_real[2 * N_COEFF_2 - i - 2]) * coeff[i];
        }

        acc_real -= (shift_reg_imag[N_COEFF - 1] - shift_reg_imag[0]) * coeff[N_COEFF - 1];
        acc_imag += (shift_reg_real[N_COEFF - 1] - shift_reg_real[0]) * coeff[N_COEFF - 1];

        hw_out_real[j] = acc_real;
        hw_out_imag[j] = acc_imag;
    }
}
