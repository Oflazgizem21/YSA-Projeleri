#pragma once
float* Add_Data(float* sample, int Size, float* x, int Dim);
float* Add_Labels(float* Labels, int Size, int label);
float* init_array_random(int len);
void Z_Score_Parameters(float* x, int Size, int dim, float* mean, float* std);
int Test_Forward(float* x, float* weight, float* bias, int neuron_count, int inputDim);
int sgn_net(float);
float desired(float);
float* Z_Score_Norm(float* Samples, int numSample, int inputDim);
float* Normalize(float* Samples, int numSample, int W, int H);
float* Train_Regress(float* samples, int numSample, int inputDim, float* weights, float* bias, float learning_rate, float min_err, int max_epoch, int& epoch);