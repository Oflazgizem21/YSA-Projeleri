#include "pch.h"      // EN ÜSTTE BU OLMALI
#include "Network.h"
#include "Process.h"  // <--- HOCANIN FONKSÝYONLARINI BURADAN ÇAÐIRIYORUZ
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>

// --- ÝÇ FONKSÝYONLAR (Sadece Network'e özel) ---
float activation(float x) {
    return tanh(x);
}
float activation_derivative(float x) {
    return 1.0f - x * x;
}


// ==========================================
// 1. TEK KATMANLI EÐÝTÝM (ORÝJÝNAL)
// ==========================================

float* train_fcn(float* Samples, int numSample, float* targets, float* Weights, float* bias, int inputDim, float learning_rate, float Min_err, int Max_epoch, int& epoch) {
    float total_err = 0.0f, fnet, f_der, desired, delta, err, net;
    float* temp = new float[Max_epoch]; 
    epoch = 0;
    do {
        total_err = 0.0f;
        for (int step = 0; step < numSample; step++) {
            //ForwardPass (ileri yayilim)
            net = 0.0f;
            for (int i = 0; i < inputDim; i++) net += Weights[i] * Samples[step * inputDim + i];
            net += bias[0];
            //sigmoid
            fnet = (2.0f / (1 + exp(-net)) - 1.0f); // Sigmoid
            //backward (geri yayýlým ve türev)
            f_der = 0.5f * (1 - fnet * fnet);   //Aktivasyon fonk turevi
            desired = (targets[step] == 0) ? 1.0f : -1.0f;
            delta = learning_rate * (desired - fnet) * f_der;
            err = desired - fnet;
            //Agirliklar guncelleniyor
            for (int i = 0; i < inputDim; i++) Weights[i] += delta * Samples[step * inputDim + i];
            bias[0] += delta;
            total_err += 0.5f * err * err;
        }
        total_err /= numSample;
        temp[epoch] = total_err;
        epoch++;
    } while ((total_err > Min_err) && (epoch < Max_epoch));
    return temp;
}

float* train_multiclass(float* Samples, int numSample, float* targets, float* Weights, float* bias, int inputDim, int numClasses, float learning_rate, float Min_err, int Max_epoch, int& epoch) {
    float total_err = 0.0f;
    float* temp = new float[Max_epoch];
    epoch = 0;
    do {
        total_err = 0.0f; // her epoch basinda hata sayacini sifirla
        for (int step = 0; step < numSample; step++) {
            float* outputs = new float[numClasses]; //Her noronun ciktisini tutacak dizi
            //FORWARD PASS(ileri yayilim) 
            for (int neuron = 0; neuron < numClasses; neuron++) {
                outputs[neuron] = 0.0f;
                for (int i = 0; i < inputDim; i++) outputs[neuron] += Weights[neuron * inputDim + i] * Samples[step * inputDim + i];
                outputs[neuron] += bias[neuron];
                outputs[neuron] = tanh(outputs[neuron]);
            }
            //BACKWARD PASS(geri yayilim) ve guncelleme
            for (int neuron = 0; neuron < numClasses; neuron++) {
                float desired = (neuron == targets[step]) ? 1.0f : -1.0f;
                float error = desired - outputs[neuron];
                float delta = learning_rate * error * (1.0f - outputs[neuron] * outputs[neuron]);
                //Agirlik guncelleme
                for (int i = 0; i < inputDim; i++) Weights[neuron * inputDim + i] += delta * Samples[step * inputDim + i];
                bias[neuron] += delta;
                total_err += 0.5f * error * error;
            }
            delete[] outputs;
        }
        total_err /= (numSample * numClasses);  //hata normalizasyonu
        temp[epoch] = total_err;
        epoch++;
    } while ((total_err > Min_err) && (epoch < Max_epoch));
    return temp;
}

// ==========================================
// 2. ÇOK KATMANLI (MLP) FONKSÝYONLAR
// ==========================================

MultiLayerNetwork* createMultiLayerNetwork(int numLayers, int* layerSizes, float learningRate, float momentum) {
    srand((unsigned)time(0));
    MultiLayerNetwork* net = new MultiLayerNetwork;
    net->numLayers = numLayers;
    net->layerSizes = new int[numLayers];
    net->momentum = momentum;

    net->weights = new float** [numLayers];
    net->biases = new float* [numLayers];
    net->activations = new float* [numLayers];
    net->deltas = new float* [numLayers];
    net->prevWeightUpdates = new float** [numLayers];
    net->prevBiasUpdates = new float* [numLayers];

    for (int l = 0; l < numLayers; l++) {
        net->layerSizes[l] = layerSizes[l];
        net->activations[l] = new float[layerSizes[l]];
        net->deltas[l] = new float[layerSizes[l]];
        net->biases[l] = new float[layerSizes[l]];
        net->prevBiasUpdates[l] = new float[layerSizes[l]];

        for (int n = 0; n < layerSizes[l]; n++) {
            net->biases[l][n] = ((float)rand() / RAND_MAX - 0.5f) * 0.1f;
            net->prevBiasUpdates[l][n] = 0.0f;
        }

        if (l > 0) {
            net->weights[l] = new float* [layerSizes[l]];
            net->prevWeightUpdates[l] = new float* [layerSizes[l]];
            for (int n = 0; n < layerSizes[l]; n++) {
                net->weights[l][n] = new float[layerSizes[l - 1]];
                net->prevWeightUpdates[l][n] = new float[layerSizes[l - 1]];
                for (int w = 0; w < layerSizes[l - 1]; w++) {
                    // Xavier init
                    float range = sqrtf(6.0f / (layerSizes[l] + layerSizes[l - 1]));
                    net->weights[l][n][w] = ((float)rand() / RAND_MAX - 0.5f) * range;
                    net->prevWeightUpdates[l][n][w] = 0.0f;
                }
            }
        }
        else {
            net->weights[l] = nullptr;
            net->prevWeightUpdates[l] = nullptr;
        }
    }
    return net;
}

// Network.h içine ekleyin/deðiþtirin
float* forwardPass(MultiLayerNetwork* net, float* input) {
    // Giriþ verisini giris katmanýna kopyala
    for (int n = 0; n < net->layerSizes[0]; n++) {
        net->activations[0][n] = input[n];
    }

    // Ara katmanlar (Hidden Layers) -> Tanh/Sigmoid kullanýr
    for (int l = 1; l < net->numLayers - 1; l++) {  //Katman dongusu (ilk katmandan basla son katmana kadar git
        for (int n = 0; n < net->layerSizes[l]; n++) {  //Noron dongusu
            float sum = net->biases[l][n];  
            for (int prev = 0; prev < net->layerSizes[l - 1]; prev++) { //Hesaplama dongusu
                sum += net->weights[l][n][prev] * net->activations[l - 1][prev];    //Onceki katmanlarý dolas ve degerleri hesapla
            }
            net->activations[l][n] = activation(sum); // Tanh
        }
    }

    // --- SON KATMAN (OUTPUT LAYER) ---
    // Eðer sýnýf sayýsý 1 ise (Regresyon) Lineer, deðilse Tanh
    int lastLayer = net->numLayers - 1;
    //Eðer son katmanda 1 nöron varsa REGRESYON yapýyoruz demektir.
    bool isRegression = (net->layerSizes[lastLayer] == 1);

    for (int n = 0; n < net->layerSizes[lastLayer]; n++) {
        float sum = net->biases[lastLayer][n];
        for (int prev = 0; prev < net->layerSizes[lastLayer - 1]; prev++) {
            sum += net->weights[lastLayer][n][prev] * net->activations[lastLayer - 1][prev];
        }

        // DÜZELTME BURADA:
        if (isRegression)
            net->activations[lastLayer][n] = sum; // Lineer (Aktivasyon yok)
        else
            net->activations[lastLayer][n] = activation(sum); // Sýnýflandýrma ise Tanh
    }

    return net->activations[net->numLayers - 1];
}

//Agirliklari hataya gore guncellemek
void backwardPass(MultiLayerNetwork* net, float* input, float* target, float learningRate) {
    //Cikis katman hatalari
    int outputLayer = net->numLayers - 1;
    int numOutputs = net->layerSizes[outputLayer];

    for (int n = 0; n < numOutputs; n++) {
        float output = net->activations[outputLayer][n];
        float error = target[n] - output;
        //DELTA hesaplanýr:hata*türev
        // Eðer regresyon ise türev 1.0, deðilse (1 - x^2)  
        if (numOutputs == 1) // Regresyon varsayýmý
            net->deltas[outputLayer][n] = error * 1.0f;
        else
            net->deltas[outputLayer][n] = error * activation_derivative(output);
    }

    //Gizli katman hatalari
    for (int l = outputLayer - 1; l >= 1; l--) {
        for (int n = 0; n < net->layerSizes[l]; n++) {
            float sum = 0.0f;
            for (int next = 0; next < net->layerSizes[l + 1]; next++) {
                sum += net->weights[l + 1][next][n] * net->deltas[l + 1][next];
            }
            net->deltas[l][n] = sum * activation_derivative(net->activations[l][n]);
        }
    }

    for (int l = 1; l < net->numLayers; l++) {
        for (int n = 0; n < net->layerSizes[l]; n++) {
            //BIAS GUNCELLEME (MOMENTUMLU)
            float biasUpdate = learningRate * net->deltas[l][n] + (net->momentum * net->prevBiasUpdates[l][n]);
            net->biases[l][n] += biasUpdate;
            net->prevBiasUpdates[l][n] = biasUpdate;

            for (int prev = 0; prev < net->layerSizes[l - 1]; prev++) {
                //AGIRLIK GUNCELLEME (MOMENTUMLU)
                float weightUpdate = learningRate * net->deltas[l][n] * net->activations[l - 1][prev]
                    + (net->momentum * net->prevWeightUpdates[l][n][prev]);
                net->weights[l][n][prev] += weightUpdate;
                net->prevWeightUpdates[l][n][prev] = weightUpdate;
            }
        }
    }
}

float* train_multilayer_classification(float* Samples, int numSample, float* targets, MultiLayerNetwork* net, int inputDim, float learningRate, float Min_err, int Max_epoch, int& epoch) {
    float* errors = new float[Max_epoch];
    epoch = 0;
    int numClasses = net->layerSizes[net->numLayers - 1];   //Sýnýf sayýsýný belirle

    float** oneHotTargets = new float* [numSample];
    for (int i = 0; i < numSample; i++) {
        oneHotTargets[i] = new float[numClasses];
        for (int c = 0; c < numClasses; c++) {
            oneHotTargets[i][c] = (c == (int)targets[i]) ? 1.0f : -1.0f;
        }
    }
    //EGÝTÝM DONGUSU
    do {
        float totalError = 0.0f;
        for (int s = 0; s < numSample; s++) {
            float* output = forwardPass(net, &Samples[s * inputDim]);   //Ornegi agdan gecir,tahmini al
            for (int c = 0; c < numClasses; c++) {
                float diff = oneHotTargets[s][c] - output[c];
                totalError += 0.5f * diff * diff;
            }
            //agirlik guncelle
            backwardPass(net, &Samples[s * inputDim], oneHotTargets[s], learningRate);
        }
        totalError /= numSample;
        errors[epoch] = totalError;
        epoch++;
    } while ((epoch < Max_epoch) && (errors[epoch - 1] > Min_err));

    //Bellek temizleme
    for (int i = 0; i < numSample; i++) delete[] oneHotTargets[i];
    delete[] oneHotTargets;

    return errors;
}

float* train_multilayer_regression(float* Samples, int numSample, float* targets, MultiLayerNetwork* net, int inputDim, float learningRate, float Min_err, int Max_epoch, int& epoch) {
    float* errors = new float[Max_epoch];
    epoch = 0;
    do {
        float totalError = 0.0f;    //her epoch basi toplam hata 0 landý
        for (int s = 0; s < numSample; s++) {
            float* output = forwardPass(net, &Samples[s * inputDim]);
            float error = targets[s] - output[0];
            totalError += 0.5f * error * error;
            float targetArray[1] = { targets[s] };
            backwardPass(net, &Samples[s * inputDim], targetArray, learningRate);
        }
        totalError /= numSample;
        errors[epoch] = totalError;
        epoch++;
    } while ((epoch < Max_epoch) && (errors[epoch - 1] > Min_err));
    return errors;
}

int test_multilayer(float* x, MultiLayerNetwork* net) {
    float* output = forwardPass(net, x);
    int predictedClass = 0;
    float maxVal = output[0];
    int numClasses = net->layerSizes[net->numLayers - 1];

    for (int c = 1; c < numClasses; c++) {
        if (output[c] > maxVal) {
            maxVal = output[c];
            predictedClass = c;
        }
    }
    return predictedClass;
}

void freeMultiLayerNetwork(MultiLayerNetwork* net) {
    if (!net) return;
    for (int l = 0; l < net->numLayers; l++) {
        delete[] net->activations[l];
        delete[] net->deltas[l];
        delete[] net->biases[l];
        delete[] net->prevBiasUpdates[l];
        if (l > 0) {
            for (int n = 0; n < net->layerSizes[l]; n++) {
                delete[] net->weights[l][n];
                delete[] net->prevWeightUpdates[l][n];
            }
            delete[] net->weights[l];
            delete[] net->prevWeightUpdates[l];
        }
    }
    delete[] net->layerSizes;
    delete[] net->weights;
    delete[] net->biases;
    delete[] net->activations;
    delete[] net->deltas;
    delete[] net->prevWeightUpdates;
    delete[] net->prevBiasUpdates;
    delete net;
}