// Sadman Saquib
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include <pthread.h>
#include <stdint.h>
#include <fcntl.h>

#define NUM_THREADS 		12

#define ARRAY_SIZE 		12000
#define ARRAY_SLICE_SIZE 	1000

// main array is there to store inputs given by the input file
int n[ARRAY_SIZE];

// results array to store the computations from the grandchild workers
int r_sum[NUM_THREADS];
double r_sqrt_sum[NUM_THREADS];
double r_geo_mean[NUM_THREADS];

// max results to store max results
int m_sum;
double m_sqrt_sum;
double m_geo_mean;

// compute sum of array slice
void* sum(void* tid) 
{
	// get array slice
	int* a = &n[((int)(intptr_t)tid) * ARRAY_SLICE_SIZE];// a[0] = n[2000]
	int r = 0;
	// add all numbers
	for (int i = 0; i < ARRAY_SLICE_SIZE; i++) 
	{
		r += a[i]; // a[0 to 999] = n[2999]
	}
	// save result
	r_sum[(int)(intptr_t)tid] = r;
	return NULL;
}

// compute square root of squares' sum of array slice
void* sqrt_sum(void* tid)
{
	// get array slice
	int* a = &n[((int)(intptr_t)tid) * ARRAY_SLICE_SIZE];
	double r = 0;
	// add squares of all numbers
	for (int i = 0; i < ARRAY_SLICE_SIZE; i++) {
		double d = (double) a[i];
		r += d * d;
	}
	// save square root of result
	r_sqrt_sum[(int)(intptr_t)tid] = sqrt(r);
	return NULL;
}

// compute geometric mean of array slice
void* geo_mean(void* tid)
{
	// get array slice
	int* a = &n[((int)(intptr_t)tid) * ARRAY_SLICE_SIZE];
	double r = 1;
	// multiply nth roots of all numbers
	for (int i = 0; i < ARRAY_SLICE_SIZE; i++) {
		r *= pow((double) a[i], (1 / (double) ARRAY_SLICE_SIZE));
	}
	// save result
	r_geo_mean[(int)(intptr_t)tid] = r;
	return NULL;
}

void* worker(void* tid)
{
	//,l,
	// create computation threads
	pthread_t th[3];
	pthread_create(&th[0], NULL, sum, tid); // thread name, attribute, method, argument
	pthread_create(&th[1], NULL, sqrt_sum, tid);
	pthread_create(&th[2], NULL, geo_mean, tid);

	// wait for computation threads to finish
	for (int i = 0; i < 3; i++)
		pthread_join(th[i], NULL);
	return NULL;
}

int main(int argc, char* argv[]) 
{
	if (argc < 3)
		exit(-1);

	// open input file and process numbers from input file
	FILE* f = fopen(argv[1], "r");
	// exit if file failed to open
	if (f == NULL)
		exit(-1);
	for (int i = 0; i < 12000; i++) 
		fscanf(f, "%d", &n[i]); // get all the numbers and store it in the global array
	fclose(f);

	// create output file
	int of = creat(argv[2], 0644);
	if (of < 0)
		exit(-1);
	
	// create worker children
	pthread_t th[NUM_THREADS];
	for (int i = 0; i < NUM_THREADS; i++)
		pthread_create(&th[i], NULL, worker, (void*)(intptr_t)i);
	
	// wait for workers to finish
	for (int i = 0; i < NUM_THREADS; i++)
		pthread_join(th[i], NULL);
	
	// compute maximum values and print output
	for (int i = 0; i < NUM_THREADS; i++)
	{
		char* out = (char*) malloc(500);
		sprintf(out, 
			"Worker Child Pthread Number = %d \t "
			"Sum = %d \t Root of the Sum of Squares = %f \t "
			"Geometric Average = %f \n",
			i, r_sum[i], r_sqrt_sum[i], r_geo_mean[i]
		);
		write(of, out, strlen(out));
		free(out);
		// set new max values
		m_sum = (m_sum < r_sum[i]) ? r_sum[i] : m_sum;
		m_sqrt_sum = (m_sqrt_sum < r_sqrt_sum[i]) ? r_sqrt_sum[i] : m_sqrt_sum;
		m_geo_mean = (m_geo_mean < r_geo_mean[i]) ? r_geo_mean[i] : m_geo_mean;
	}

	// print final outputs
	char* out = (char*) malloc(500);
	sprintf(out,
		"Main program thread: Max of the Sums = %d \n"
		"Main program thread: Max of the root of the sum of the squares = %f \n"
		"Main program thread: Max of the Geometric Averages = %f \n"
		"Main program thread: Terminating. \n",
		m_sum, m_sqrt_sum, m_geo_mean
	);
	write(of, out, strlen(out));
	free(out);
	close(of);

	exit(0);
}
