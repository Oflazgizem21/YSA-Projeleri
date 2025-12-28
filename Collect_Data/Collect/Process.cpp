#include "pch.h"
#include "Form1.h"
#include "Process.h"
#include <cmath>

float* Add_Data(float* sample, int Size, float* x, int Dim) {
	float* temp;
	temp = new float[Size * Dim];
	for (int i = 0; i < (Size - 1) * Dim; i++)
		temp[i] = sample[i];
	for (int i = 0; i < Dim; i++)
		temp[(Size - 1) * Dim + i] = x[i];
	//Deallocate memory
	delete[] sample;
	return temp;
}//Add_data
float* Add_Labels(float* Labels, int Size, int label) {
	float* temp;
	temp = new float[Size];
	for (int i = 0; i < Size - 1; i++)
		temp[i] = Labels[i];
	temp[Size - 1] = float(label);
	//Deallocate memory
	delete[] Labels;
	return temp;
}
float* init_array_random(int len) {
	float* arr = new float[len];
	for (int i = 0; i < len; i++)
		arr[i] = ((float)rand() / RAND_MAX) - 0.5f;
	return arr;
}
void Z_Score_Parameters(float* x, int Size, int dim, float* mean, float* std) {

	float* Total = new float[dim];

	int i, j;
	for (i = 0; i < dim; i++) {
		mean[i] = std[i] = Total[i] = 0.0;
	}
	for (i = 0; i < Size; i++)
		for (j = 0; j < dim; j++)
			Total[j] += x[i * dim + j];
	for (i = 0; i < dim; i++)
		mean[i] = Total[i] / float(Size);

	for (i = 0; i < Size; i++)
		for (j = 0; j < dim; j++)
			std[j] += ((x[i * dim + j] - mean[j]) * (x[i * dim + j] - mean[j]));

	for (j = 0; j < dim; j++)
		std[j] = sqrt(std[j] / float(Size));

	delete[] Total;

}//Z_Score_Parameters

//EGİTİLMİS MODELLE TAHMİN YAPMAK ICIN(TEST FONK)
int Test_Forward(float* x, float* weight, float* bias, int num_Class, int inputDim) {
	int i, j, index_Max; //index_Max:en yuksek ciktiya sahip sinif indeksi
	if (num_Class > 2) {
		float* output = new float[num_Class];
		// Calculation of the output layer input
		for (i = 0; i < num_Class; i++) {
			output[i] = 0.0f;
			for (j = 0; j < inputDim; j++)
				output[i] += weight[i * inputDim + j] * x[j];
			output[i] += bias[i];
		}
		for (i = 0; i < num_Class; i++)
			output[i] = tanh(output[i]);

		//Max çıktılı noronu bul (Kazanan hepsini alır yaklasimi)
		float temp = output[0];
		index_Max = 0;
		for (i = 1; i < num_Class; i++)
			if (temp < output[i]) {
				temp = output[i];
				index_Max = i;
			}

		delete[] output;
	}
	else {
		float output = 0.0f;
		for (j = 0; j < inputDim; j++)
			output += weight[j] * x[j];
		output += bias[0];
		output = tanh(output);	//Çıktıyı +1 ile -1 arasında
		if (output > 0.0f)
			index_Max = 0;	
		else index_Max = 1;
	}
	return index_Max;

}//

int sgn_net(float net) {
	if (net > 0 || net == 0)
		return +1;
	else return -1;
}
float desired(float a) {
	if (a == 1)
		return -1;
	else return +1;
}

float* Z_Score_Norm(float* x, int Size, int dim) { // bunu da d�zelt 
	float* mean = new float[dim];
	float* std = new float[dim];
	float* Total = new float[dim];
	float* temp = new float[Size * dim];
	int i, j;
	for(i=0; i < dim; i++) {
		mean[i] = std[i] = Total[i] = 0.0;
	}

	for(i = 0; i < Size; i++)
		for(j=0; j < dim; j++)
			Total[j] += x[i * dim + j];

	for(i = 0; i < dim; i++)
		mean[i] = Total[i] / float(Size);

	for (i = 0; i < Size; i++)
		for (j = 0; j < dim; j++)
			std[j] += ((x[i * dim + j] - mean[j]) * (x[i * dim + j] - mean[j]));

	for (j = 0; j < dim; j++)
		std[j] = sqrt(std[j] / float(Size));

	for(i = 0; i < Size; i++)
		for(j = 0; j < dim; j++)
			temp[i * dim + j] = (x[i * dim + j] - mean[j]) / std[j];

	delete[] mean;
	delete[] std;
	delete[] Total;
	return temp;
}//Z_Score

float* Normalize(float* Samples, int numSample, int W, int H) {
	int Dim = 2; //örnek boyutu
	float* temp = new float[Dim];
	temp[0] = float(W);
	temp[1] = float(H);
	float* norm = new float[numSample * Dim];
	for(int i = 0; i < numSample; i++) {
		for (int j = 0; j < Dim; j++) {
			norm[i * Dim + j] = Samples[i * Dim + j] / temp[j];
		}
	}
	delete[] temp;
	return norm;
}

float* Train_Regress(float* samples, int numSample, int inputDim, float* weights, float* bias,
	float learning_rate, float min_error, int max_epoch, int& epoch) {

	if (numSample <= 0 || !samples) return nullptr;

	float* errors = new float[max_epoch];
	float best_error = FLT_MAX;
	float best_weight = weights[0];
	float best_bias = bias[0];

	for (epoch = 0; epoch < max_epoch; epoch++) {
		float total_error = 0.0f;
		float weight_gradient = 0.0f;
		float bias_gradient = 0.0f;

		// Gradient hesapla
		for (int i = 0; i < numSample; i++) {
			float x = samples[i * inputDim];        // input feature (x koordinatı)
			float y_true = samples[i * inputDim + 1]; // target value (y koordinatı)

			// Prediction: y_pred = w*x + b
			float y_pred = weights[0] * x + bias[0];

			// Error
			float error = y_pred - y_true;

			// Gradients
			weight_gradient += error * x;
			bias_gradient += error;

			// MSE için error topla
			total_error += error * error;
		}

		// Ortalama gradient
		weight_gradient /= numSample;
		bias_gradient /= numSample;

		// Weights ve bias'ı güncelle
		weights[0] -= learning_rate * weight_gradient;
		bias[0] -= learning_rate * bias_gradient;

		// Ortalama error'ü kaydet
		float mse = total_error / numSample;
		errors[epoch] = mse;

		// Best parameters'i takip et
		if (mse < best_error) {
			best_error = mse;
			best_weight = weights[0];
			best_bias = bias[0];
		}

		// Minimum error'e ulaşıldı mı kontrol et
		if (mse < min_error) {
			break;
		}

		// Learning rate decay (isteğe bağlı)
		if (epoch > 0 && epoch % 200 == 0) {
			learning_rate *= 0.95f;
		}
	}

	// En iyi parametrelere geri dön
	weights[0] = best_weight;
	bias[0] = best_bias;

	return errors;
}