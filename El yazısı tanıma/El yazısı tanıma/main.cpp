#include "MyForm.h"
#include "NeuralNetwork.h"

using namespace System;
using namespace System::Windows::Forms;

// Programýn giriþ noktasý
[STAThreadAttribute]
int main(array<String^>^ args)
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    // Formun bulunduðu namespace'e göre deðiþtir
    Elyazýsýtanýma::MyForm form;
    Application::Run(% form);

    return 0;
}