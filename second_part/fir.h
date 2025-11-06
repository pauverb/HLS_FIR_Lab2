

#ifndef FIR_H_
#define FIR_H_
#include <vector>
#include <complex>
#include<ap_fixed.h>
#include <ap_int.h>

#define N_COEFF 51
#define N_COEFF_2 26
#define SIGNAL_SIZE 256
typedef ap_fixed<16,16>	coef_reg_t;
typedef ap_fixed<16,16>	input_data_t;
typedef ap_fixed<32,32>	hw_out_t;
typedef ap_fixed<32,32>	acc_t;

// Pragma below Specifies sds++ Compiler to Generate a Programmable Logic Design
// Which has Direct Memory Interface with DDR and PL.
//#pragma SDS data zero_copy(signal[0:signal_length],coeff[0:N_COEFF],hw_out[0:signal_length]) //The pragma specifies that certain data should be treated as "zero_copy,"
//which typically means that the data should be directly accessible from hardware without copying it.

void fir_shift_register_accel(input_data_t signal_real[SIGNAL_SIZE], input_data_t signal_imag[SIGNAL_SIZE],hw_out_t hw_out_real[SIGNAL_SIZE], hw_out_t hw_out_imag[SIGNAL_SIZE]);

#endif
