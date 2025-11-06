
//#include "fir.h"
#include <vector>
#include <complex>
#include<ap_fixed.h>
#include <ap_int.h>

typedef ap_fixed<16,16>	coef_reg_t;
typedef ap_fixed<16,16>	input_data_t;
typedef ap_fixed<32,32>	hw_out_t;
typedef ap_fixed<32,32>	acc_t;
//typedef ap_ufixed<1,1> type3;

#define N_COEFF 51
#define N_COEFF_2 26
//#define SIGNAL_SIZE 256


/*typedef short	coef_reg_t;
typedef short	input_data_t;
typedef int	hw_out_t;
typedef int	acc_t;*/
//typedef int type3;


/*extern  input_data_t shift_reg_imag[N_COEFF];
extern input_data_t shift_reg_real[N_COEFF];*/

// FIR using shift register
//void  fir_alg(input_data_t x_real, input_data_t x_imag, hw_out_t *output_real_is,  hw_out_t *output_imag_is)
void  fir_alg(input_data_t x_real, input_data_t x_imag, hw_out_t *output_is)

{


	coef_reg_t  coeff[N_COEFF]={30, 89, -81, 120, -447, -569, 251, -215, 252, -200, 455, 11, 554, 292, 572, 680, 403, 1122, -34, 1566, -897, 1946, -2697, 2202, -10159, -14092, 10159, 2202, 2697, 1946, 897, 1566, 34, 1122, -403, 680, -572, 292, -554, 11, -455, -200, -252, -215, -251, -569, 447, 120, 81, 89, -30};


	static  input_data_t shift_reg_imag[N_COEFF];
	static input_data_t shift_reg_real[N_COEFF];

#pragma HLS ARRAY_PARTITION variable=shift_reg_real complete dim=0
#pragma HLS ARRAY_PARTITION variable=shift_reg_imag complete dim=0
#pragma HLS ARRAY_PARTITION variable=coeff complete dim=0




	outer_loop:
	{
#pragma HLS PIPELINE
		acc_t acc_real = 0;
		acc_t acc_imag = 0;

		 input_data_t cast_acc_real=0;
		 input_data_t cast_acc_imag=0;

		 acc_t hwout_real_is=0;
		 acc_t hwout_imag_is=0;


		// signal shifting
		shift_loop:
		for (int i = N_COEFF-1; i >= 1; --i) {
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

		cast_acc_real=acc_real;
		cast_acc_imag=acc_imag;

		hwout_real_is = cast_acc_real*cast_acc_real;
		hwout_imag_is =  cast_acc_imag* cast_acc_imag;

		*output_real_is = acc_real;
		*output_imag_is = acc_imag;
		//*output_is = hwout_real_is+hwout_imag_is;



	}

}

