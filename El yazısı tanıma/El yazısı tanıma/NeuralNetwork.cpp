#include "NeuralNetwork.h"

NeuralNetwork::NeuralNetwork(int inputN, int hiddenN, int outputN, double lr) {
    inputNodes = inputN;
    hiddenNodes = hiddenN;
    outputNodes = outputN;
    learningRate = lr;

    srand((unsigned)time(0));

    // Matris bellek ayýrma
    wih = new double* [hiddenNodes];
    for (int i = 0; i < hiddenNodes; i++) {
        wih[i] = new double[inputNodes];
        for (int j = 0; j < inputNodes; j++) {
            wih[i][j] = ((double)rand() / RAND_MAX) * 2.0 - 1.0; // -1.0 ile +1.0 arasý
        }
    }

    who = new double* [outputNodes];
    for (int i = 0; i < outputNodes; i++) {
        who[i] = new double[hiddenNodes];
        for (int j = 0; j < hiddenNodes; j++) {
            who[i][j] = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
        }
    }

    bias_h = new double[hiddenNodes];
    for (int i = 0; i < hiddenNodes; i++) {
        bias_h[i] = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
    }

    bias_o = new double[outputNodes];
    for (int i = 0; i < outputNodes; i++) {
        bias_o[i] = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
    }

    hiddenOutputs = new double[hiddenNodes];
    finalOutputs = new double[outputNodes];
}

NeuralNetwork::~NeuralNetwork() {
    for (int i = 0; i < hiddenNodes; i++)
        delete[] wih[i];
    delete[] wih;

    for (int i = 0; i < outputNodes; i++)
        delete[] who[i];
    delete[] who;
   
    delete[] bias_h;
    delete[] bias_o;

    delete[] hiddenOutputs;
    delete[] finalOutputs;
}

double NeuralNetwork::sigmoid(double x) {
    return 1.0 / (1.0 + exp(-x));
}

double NeuralNetwork::sigmoidDerivative(double x) {
    return x * (1.0 - x);
}

void NeuralNetwork::train(double* inputs, double* targets) {
    // ---- Forward pass ----
    for (int i = 0; i < hiddenNodes; i++) {
        double sum = 0.0;
        for (int j = 0; j < inputNodes; j++)
            sum += wih[i][j] * inputs[j];
        sum += bias_h[i]; //Bias eklendi
        hiddenOutputs[i] = sigmoid(sum);
    }

    for (int i = 0; i < outputNodes; i++) {
        double sum = 0.0;
        for (int j = 0; j < hiddenNodes; j++)
            sum += who[i][j] * hiddenOutputs[j];
        sum += bias_o[i]; //bias eklendi
        finalOutputs[i] = sigmoid(sum);
    }

    // ---- Hata hesaplama ----
    double* outputErrors = new double[outputNodes];
    for (int i = 0; i < outputNodes; i++)
        outputErrors[i] = targets[i] - finalOutputs[i];

    // ---- Geri yayýlým (Backpropagation) ----
    // A) Çýkýþ Katmaný Aðýrlýklarýný ve Biaslarýný Güncelle
    // Formül: Delta = lr * Hata * Türev(Çýktý) * GizliKatmanÇýktýsý
    for (int i = 0; i < outputNodes; i++) {
        // Gradyan hesapla
        double gradient = outputErrors[i] * sigmoidDerivative(finalOutputs[i]);
        double deltaBias = learningRate * gradient;

        // Bias güncelle
        bias_o[i] += deltaBias;

        // Aðýrlýklarý güncelle
        for (int j = 0; j < hiddenNodes; j++) {
            double deltaWeight = deltaBias * hiddenOutputs[j];
            who[i][j] += deltaWeight;
        }
    }

    double* hiddenErrors = new double[hiddenNodes];
    for (int i = 0; i < hiddenNodes; i++) {
        double err = 0.0;
        for (int j = 0; j < outputNodes; j++)
            err += outputErrors[j] * who[j][i];
        hiddenErrors[i] = err;
    }

    // B) Giriþ-Gizli Katman Aðýrlýklarýný ve Biaslarýný Güncelle
    for (int i = 0; i < hiddenNodes; i++) {
        // Gradyan hesapla
        double gradient = hiddenErrors[i] * sigmoidDerivative(hiddenOutputs[i]);
        double deltaBias = learningRate * gradient;

        // Bias güncelle
        bias_h[i] += deltaBias;

        // Aðýrlýklarý güncelle
        for (int j = 0; j < inputNodes; j++) {
            double deltaWeight = deltaBias * inputs[j];
            wih[i][j] += deltaWeight;
        }
    }

    delete[] outputErrors;
    delete[] hiddenErrors;
}

int NeuralNetwork::predict(double* inputs) {
    // ---- Forward pass ----
    for (int i = 0; i < hiddenNodes; i++) {
        double sum = 0.0;
        for (int j = 0; j < inputNodes; j++)
            sum += wih[i][j] * inputs[j];
        sum += bias_h[i];
        hiddenOutputs[i] = sigmoid(sum);
    }

    double maxVal = -1.0;
    int maxIndex = -1;

    for (int i = 0; i < outputNodes; i++) {
        double sum = 0.0;
        for (int j = 0; j < hiddenNodes; j++)
            sum += who[i][j] * hiddenOutputs[j];
        sum += bias_o[i];
        finalOutputs[i] = sigmoid(sum);

        if (finalOutputs[i] > maxVal) {
            maxVal = finalOutputs[i];
            maxIndex = i;
        }
    }

    return maxIndex;
}

double* NeuralNetwork::getHiddenLayerOutputs(double* inputs) {
    // Sadece Hidden layer'a kadar iþlem yap (Yarý Forward Pass)
    for (int i = 0; i < hiddenNodes; i++) {
        double sum = 0.0;
        for (int j = 0; j < inputNodes; j++)
            sum += wih[i][j] * inputs[j];
        sum += bias_h[i];
        hiddenOutputs[i] = sigmoid(sum);
    }
    return hiddenOutputs; // Sýkýþtýrýlmýþ öznitelikler (features)
}