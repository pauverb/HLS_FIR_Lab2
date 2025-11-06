#include <ap_fixed.h>
#include <ap_int.h>
#include <iostream>
//#include "fir_sam.h"


#define N	51*2

#define NN  51

//#define  NNN 25
#define NNNN 26

#define n     5


typedef ap_fixed<16,16>	coef_t;
typedef ap_fixed<32,32>	out_data_t;//
typedef ap_fixed<16,16>	inp_data_t;//remember each out put is 16 bit I and 16 Q
typedef ap_fixed<32,32>	acc_t;//51 multiply by 2,  log2(N), log2(51)
typedef ap_ufixed<1,1> type3;




void  fir_alg(inp_data_t x_real, inp_data_t x_imag, out_data_t *output_real_is,  out_data_t *output_imag_is)
{
//#pragma HLS INTERFACE ap_ovld port=output_imag_is
//#pragma HLS INTERFACE ap_ovld port=output_real_is
//#pragma HLS INTERFACE ap_vld port=x_imag
//#pragma HLS INTERFACE ap_vld port=x_real



	static const coef_t   filter_cmplx_coeffs_real[NNNN]={89,120,-569,-215,-200,11,292,680,1122,1566,1946,2202,-14092,2202,1946,1566,1122,680,292,11,-200,-215,-569,120,89,0};//SYMMTERIC along the centre
//#pragma HLS ARRAY_PARTITION variable=filter_cmplx_coeffs_real complete dim=1

	static const coef_t   filter_cmplx_coeffs_imag[NNNN]={30,-81,-447,251,252,455,554,572,403,-34,-897,-2697,-10159,10159,2697,897,34,-403,-572,-554,-455,-252,-251,447,81,-30 };
//#pragma HLS ARRAY_PARTITION variable=filter_cmplx_coeffs_imag complete dim=1



	static acc_t mult_real_real[NNNN] = {0};
//#pragma HLS ARRAY_PARTITION variable=mult_real_real complete dim=1
	static acc_t mult_cmplx_cmplx[NNNN]= {0};
//#pragma HLS ARRAY_PARTITION variable=mult_cmplx_cmplx complete dim=1
	static acc_t mult_real_cmplx[NNNN]=  {0};
//#pragma HLS ARRAY_PARTITION variable=mult_real_cmplx complete dim=1
	static acc_t mult_cmplx_real[NNNN]= {0};
//#pragma HLS ARRAY_PARTITION variable=mult_cmplx_real complete dim=1

	acc_t real_sum_1;
	acc_t real_sum_2;
	acc_t imag_sum_1;
	acc_t imag_sum_2;


	static inp_data_t shift_reg[N];
//#pragma HLS ARRAY_PARTITION variable=shift_reg complete dim=1


	char k;
	static acc_t acc_real;
	static acc_t acc_imag;




	acc_real=0;
	acc_imag=0;

	Shift_Loop: for (int i=N-1;i>=3;i-=2)
	{
//#pragma HLS UNROLL



		shift_reg[i]=shift_reg[i-2];
		shift_reg[i-1]=shift_reg[i-3];


	}


	shift_reg[0]=x_real;
	shift_reg[1]=x_imag;


	k=0;
	Shift_Loop_tick_1: for (int i=0;i<= NNNN-1 ;i+=1)//lets assume n to be 5 for now, 0,1; 2,3,4,5, 3 complex values//this is in parallel
	{
//#pragma HLS PIPELINE
//#pragma HLS UNROLL factor=12


		mult_cmplx_real[i]= shift_reg[k]*filter_cmplx_coeffs_imag[i];
		mult_cmplx_cmplx[i]= shift_reg[k+1]*filter_cmplx_coeffs_imag[i];

		mult_real_real[i] = shift_reg[k+2]*filter_cmplx_coeffs_real[i];
	    mult_real_cmplx[i]=  shift_reg[k+3]*filter_cmplx_coeffs_real[i];


		k=k+4;



	}

	real_sum_1=0;
	real_sum_2=0;
	imag_sum_1=0;
	imag_sum_2=0;
	;
	Shift_Loop_tick_2: for (int i=0;i<= NNNN-1 ;i++)
	{
//#pragma HLS UNROLL
		real_sum_1=real_sum_1+ mult_real_real[i];

		real_sum_2=real_sum_2- mult_cmplx_cmplx[i];

		imag_sum_1=imag_sum_1+ mult_real_cmplx[i];

		imag_sum_2=imag_sum_2+ mult_cmplx_real[i];

	}



	*output_real_is=real_sum_1+real_sum_2;
	*output_imag_is=imag_sum_1+imag_sum_2;



}

















