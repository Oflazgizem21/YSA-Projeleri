#pragma once

// ==========================================
// 1. STRUCT TANIMI (EN BAÞTA OLMALI)
// ==========================================
struct MultiLayerNetwork {
    int numLayers;    //katman sayisi (orn: 3)
    int* layerSizes;  //her katmandaki noron sayisi (orn: [2,4,1]) 

    // Pointer dizileri
    float*** weights;   //3 boyutlu dizi (katman -> noron -> baglanti)
    float** biases;     //2 boyutlu dizi (katman ->noron)
    float** activations;    //o anki noron cikislari (forward pass icin)
    float** deltas;     //hata terimleri (backward pass icin)

    // Momentum
    float*** prevWeightUpdates; //bir onceki agirlik degisimi
    float** prevBiasUpdates;    //bir onceki bias degisimi
    float momentum;             //katsayi (0.9)
};

// ==========================================
// 2. TEK KATMANLI EÐÝTÝM FONKSÝYONLARI
// ==========================================
// (Bunlar hocanýn dosyasýnda olmadýðý için burada kalýyor)
float* train_fcn(float* Samples, int numSample, float* targets, float* Weights, float* bias, int inputDim, float learning_rate, float Min_err, int Max_epoch, int& epoch);
float* train_multiclass(float* Samples, int numSample, float* targets, float* Weights, float* bias, int inputDim, int numClasses, float learning_rate, float Min_err, int Max_epoch, int& epoch);

// ==========================================
// 3. ÇOK KATMANLI (MLP) FONKSÝYONLAR
// ==========================================
MultiLayerNetwork* createMultiLayerNetwork(int numLayers, int* layerSizes, float learningRate, float momentum);
float* forwardPass(MultiLayerNetwork* net, float* input);
void backwardPass(MultiLayerNetwork* net, float* input, float* target, float learningRate);

float* train_multilayer_classification(float* Samples, int numSample, float* targets, MultiLayerNetwork* net, int inputDim, float learningRate, float Min_err, int Max_epoch, int& epoch);
float* train_multilayer_regression(float* Samples, int numSample, float* targets, MultiLayerNetwork* net, int inputDim, float learningRate, float Min_err, int Max_epoch, int& epoch);

int test_multilayer(float* x, MultiLayerNetwork* net);
void freeMultiLayerNetwork(MultiLayerNetwork* net);