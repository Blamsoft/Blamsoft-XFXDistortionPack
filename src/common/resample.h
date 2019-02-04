//------------------------------------------------------------------------
//  XFX Distortion Pack
//  Copyright (C) 2019  Blamsoft, Inc.
//------------------------------------------------------------------------
#define SAMPLES_PER_ZERO_CROSSING 512
#define KAISER_BETA 6
#define NUMBER_OF_ZERO_CROSSINGS 6
#define MAX_ORDER 10

class circular_buffer_t;

class resample_t {
	public:
		resample_t();
		~resample_t();
		int ccrma(circular_buffer_t *input,  
				  circular_buffer_t *output, 
				  double in_size,
				  double rho,
				  double *index_double);
		int pirp(circular_buffer_t *input,  
				 circular_buffer_t *output, 
				 double in_size,
				 double out_size,
				 int order,
				 double rho, 
				 bool strict,
				 double *index_double);
	private:
		void create_window(int number_of_zero_crossings);
		// windowed sinc
		double *h;
};
