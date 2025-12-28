#pragma once
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>

class NeuralNetwork {
private:
    int inputNodes;         //Giris katmani noron sayisi 784
    int hiddenNodes;        //Gizli katman noron sayisi 128
    int outputNodes;        //Cikis katmani noron sayisi 10
    double learningRate;    

    double* bias_h; //Gizli katman biaslarý
    double* bias_o; // Çýkýþ katmaný biaslarý

    //Agirlik matrisleri
    double** wih; // input -> hidden [128x784]
    double** who; // hidden -> output [128x10]

    double* hiddenOutputs;  //gizli katman ciktilari
    double* finalOutputs;   //cikis katman ciktilari

public:
    NeuralNetwork(int inputN, int hiddenN, int outputN, double lr);
    ~NeuralNetwork();

    void train(double* inputs, double* targets);
    int predict(double* inputs);
    double sigmoid(double x);
    double sigmoidDerivative(double x);
    //Autoencoder kýsmýna baþlýypz
    //Sýkýþtýrýlmýþ veriyi (gizli katman çýktýsýný) almak için
    double* getHiddenLayerOutputs(double* inputs);
};
