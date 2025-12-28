#pragma once
#include "NeuralNetwork.h"
#include <string>
#include <cstring>

namespace Elyazısıtanıma {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//Ağı burada baslatiyoruz
			//NeuralNetwork nesnesini oluşturuyoruz: 
			// 784 giriş(28x28 piksel,128 gizli katman, 10 çıkış (0-9 rakamları),learning rate=0.1
			nn = new NeuralNetwork(784, 128, 10, 0.1);

			
			
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
			if (nn) delete nn; //NeuralNetwork belleğini temizle
			//Egitim verileri icin ayirdigimiz devasa dizileri siliyoruz
			if (train_inputs) {
				for (int i = 0; i < 30; i++) delete[] train_inputs[i]; //her satiri tek tek sil
				delete[] train_inputs;
			}
			if (train_labels) delete[] train_labels; //etiketleri sil
		}
	private:
		bool drawing = false; // fare basılı mı kontrolü
		System::Drawing::Point lastPoint; //önceki fare noktası
		Bitmap^ canvas; //çizimi tutacak bitmap
		
		NeuralNetwork* nn;
		// Artık pointer ile dinamik allocation
		const int TRAIN_SIZE = 1000;	  //Eğitim veri seti boyutu 1000)
		double** train_inputs = nullptr;  // 1000x784 bpyutunda matris
		int* train_labels = nullptr;      //1000 etiket

		const int TEST_SIZE = 100;		  
		double** test_inputs = nullptr;
		int* test_labels = nullptr;

		NeuralNetwork* ae_net;  //Autoencoder Ağı (YENİ)

	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::Button^ button1;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Button^ button2;
	private: System::Windows::Forms::DataVisualization::Charting::Chart^ chart1;

	private: System::Windows::Forms::CheckBox^ checkBoxAE;
	private: System::Windows::Forms::Button^ btnTest;
	private: System::Windows::Forms::Button^ btnEgit;


	protected:

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataVisualization::Charting::ChartArea^ chartArea1 = (gcnew System::Windows::Forms::DataVisualization::Charting::ChartArea());
			System::Windows::Forms::DataVisualization::Charting::Legend^ legend1 = (gcnew System::Windows::Forms::DataVisualization::Charting::Legend());
			System::Windows::Forms::DataVisualization::Charting::Series^ series1 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->button2 = (gcnew System::Windows::Forms::Button());
			this->chart1 = (gcnew System::Windows::Forms::DataVisualization::Charting::Chart());
			this->checkBoxAE = (gcnew System::Windows::Forms::CheckBox());
			this->btnTest = (gcnew System::Windows::Forms::Button());
			this->btnEgit = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chart1))->BeginInit();
			this->SuspendLayout();
			// 
			// pictureBox1
			// 
			this->pictureBox1->BackColor = System::Drawing::SystemColors::ButtonHighlight;
			this->pictureBox1->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->pictureBox1->Location = System::Drawing::Point(52, 30);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(490, 589);
			this->pictureBox1->TabIndex = 0;
			this->pictureBox1->TabStop = false;
			this->pictureBox1->Click += gcnew System::EventHandler(this, &MyForm::pictureBox1_Click);
			this->pictureBox1->MouseDown += gcnew System::Windows::Forms::MouseEventHandler(this, &MyForm::pictureBox1_MouseDown);
			this->pictureBox1->MouseMove += gcnew System::Windows::Forms::MouseEventHandler(this, &MyForm::pictureBox1_MouseMove);
			this->pictureBox1->MouseUp += gcnew System::Windows::Forms::MouseEventHandler(this, &MyForm::pictureBox1_MouseUp);
			// 
			// button1
			// 
			this->button1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->button1->Location = System::Drawing::Point(694, 43);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(171, 38);
			this->button1->TabIndex = 1;
			this->button1->Text = L"Tahmin Et";
			this->button1->UseVisualStyleBackColor = true;
			this->button1->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->label1->Location = System::Drawing::Point(737, 114);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(61, 22);
			this->label1->TabIndex = 2;
			this->label1->Text = L"Sonuç";
			// 
			// button2
			// 
			this->button2->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 10.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->button2->Location = System::Drawing::Point(937, 43);
			this->button2->Name = L"button2";
			this->button2->Size = System::Drawing::Size(130, 38);
			this->button2->TabIndex = 3;
			this->button2->Text = L"Temizle";
			this->button2->UseVisualStyleBackColor = true;
			this->button2->Click += gcnew System::EventHandler(this, &MyForm::button2_Click);
			// 
			// chart1
			// 
			chartArea1->Name = L"ChartArea1";
			this->chart1->ChartAreas->Add(chartArea1);
			legend1->Name = L"Legend1";
			this->chart1->Legends->Add(legend1);
			this->chart1->Location = System::Drawing::Point(706, 295);
			this->chart1->Name = L"chart1";
			series1->ChartArea = L"ChartArea1";
			series1->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::Line;
			series1->Legend = L"Legend1";
			series1->Name = L"Series1";
			this->chart1->Series->Add(series1);
			this->chart1->Size = System::Drawing::Size(300, 300);
			this->chart1->TabIndex = 4;
			this->chart1->Text = L"chart1";
			// 
			// checkBoxAE
			// 
			this->checkBoxAE->AutoSize = true;
			this->checkBoxAE->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.2F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->checkBoxAE->Location = System::Drawing::Point(706, 244);
			this->checkBoxAE->Name = L"checkBoxAE";
			this->checkBoxAE->Size = System::Drawing::Size(194, 24);
			this->checkBoxAE->TabIndex = 6;
			this->checkBoxAE->Text = L"Autoencoder Kullan";
			this->checkBoxAE->UseVisualStyleBackColor = true;
			// 
			// btnTest
			// 
			this->btnTest->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->btnTest->Location = System::Drawing::Point(706, 166);
			this->btnTest->Name = L"btnTest";
			this->btnTest->Size = System::Drawing::Size(159, 33);
			this->btnTest->TabIndex = 7;
			this->btnTest->Text = L"Test Basarisi";
			this->btnTest->UseVisualStyleBackColor = true;
			this->btnTest->Click += gcnew System::EventHandler(this, &MyForm::button3_Click);
			// 
			// btnEgit
			// 
			this->btnEgit->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->btnEgit->Location = System::Drawing::Point(953, 166);
			this->btnEgit->Name = L"btnEgit";
			this->btnEgit->Size = System::Drawing::Size(114, 33);
			this->btnEgit->TabIndex = 8;
			this->btnEgit->Text = L"Ağı eğit";
			this->btnEgit->UseVisualStyleBackColor = true;
			this->btnEgit->Click += gcnew System::EventHandler(this, &MyForm::btnEgit_Click);
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::AppWorkspace;
			this->ClientSize = System::Drawing::Size(1283, 667);
			this->Controls->Add(this->btnEgit);
			this->Controls->Add(this->btnTest);
			this->Controls->Add(this->checkBoxAE);
			this->Controls->Add(this->chart1);
			this->Controls->Add(this->button2);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->pictureBox1);
			this->Name = L"MyForm";
			this->Text = L"MyForm";
			this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chart1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e) {
		canvas = gcnew Bitmap(pictureBox1->Width, pictureBox1->Height);
		pictureBox1->Image = canvas;

		// Tuvali siyah yap
		Graphics^ g = Graphics::FromImage(canvas);
		g->Clear(Color::Black);
		delete g;
		
		const char* path = "C:\\Users\\Gizem\\Desktop\\El yazısı tanıma\\mnist_train_set.csv";
		const char* test_veri = "C:\\Users\\Gizem\\Desktop\\El yazısı tanıma\\mnist_test.csv";
		// 1. Dengeli veriyi yükle
		LoadBalancedData(path);
		LoadTestData(test_veri);
		// 2. Ağı Eğit
		TrainNetwork();
	}

	private: System::Void pictureBox1_Click(System::Object^ sender, System::EventArgs^ e) {
	}

	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
		// Çizimi 28x28 boyutuna küçült
		int size = 28;
		Bitmap^ resized = gcnew Bitmap(size, size);

		// Yüksek kaliteli yeniden boyutlandırma
		Graphics^ g = Graphics::FromImage(resized);
		g->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::HighQualityBicubic;
		g->DrawImage(canvas, 0, 0, size, size);
		delete g;

		// Gri tonlamalı pikselleri oku ve MNIST formatına çevir
		double* inputs = new double[size * size];

		for (int y = 0; y < size; y++) {
			for (int x = 0; x < size; x++) {
				Color c = resized->GetPixel(x, y);
				
				//RGB ortalamasını al (Gri tonlama) ve 255 e bol(Normalizasyon)
				double gray = ((c.R + c.G + c.B) / 3.0) / 255.0; // 0-1 arası
				double mnist_gray = gray; 


				inputs[y * size + x] = mnist_gray;
			}
		}

		delete resized;  //Bitmap silinir

		// --- DEBUG KODU BAŞLANGIÇ ---
// Ağa giden resmi görmek için ASCII sanatı yapalım
		String^ debugResim = "";
		for (int y = 0; y < 28; y++) {
			for (int x = 0; x < 28; x++) {
				// Pikselleri kontrol et
				if (inputs[y * 28 + x] > 0.5) debugResim += "#"; // Koyu yerler
				else if (inputs[y * 28 + x] > 0.2) debugResim += "."; // Gri yerler
				else debugResim += " "; // Boş yerler
			}
			debugResim += "\n";
		}
		MessageBox::Show(debugResim, "Ağın Gördüğü Resim");
		// --- DEBUG KODU BİTİŞ ---

		//TAHMIN ETME
		int tahmin = -1;
		if (checkBoxAE->Checked) {
			if (ae_net == nullptr) {
				MessageBox::Show("Lütfen önce Autoencoder modunda (kutucuğu işaretleyip) eğitim yapın!");
				delete[] inputs; // Bellek sızıntısını önle
				return;
			}
			// 1. Resmi sıkıştır
			double* features = ae_net->getHiddenLayerOutputs(inputs);
			// 2. Sıkıştırılmış veriyi tahmin et
			tahmin = nn->predict(features);
		}
		else {
			// Normal mod
			tahmin = nn->predict(inputs);
		}
		label1->Text = "Tahmin edilen rakam: " + tahmin.ToString();

		delete[] inputs;
 	}

	private: System::Void pictureBox1_MouseDown(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
		drawing = true;
		lastPoint = e->Location;
	}
	
	private: System::Void pictureBox1_MouseMove(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
		if (drawing) {
			Graphics^ g = Graphics::FromImage(canvas);
			Pen^ pen = gcnew Pen(Color::White, 40); //kalınlık 
			//Kalemi daha yumuşak hale getirdim 
			pen->StartCap = System::Drawing::Drawing2D::LineCap::Round;
			pen->EndCap = System::Drawing::Drawing2D::LineCap::Round;
			pen->LineJoin = System::Drawing::Drawing2D::LineJoin::Round;
			//SmoothingMode::AntiAlias satırı çizgileri daha pürüzsüz hale getirdim
			g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
			g->DrawLine(pen, lastPoint, e->Location);
			lastPoint = e->Location;
			pictureBox1->Invalidate(); //pictureBox güncelle
			delete g;
			delete pen;
		}
	}

	private: System::Void pictureBox1_MouseUp(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
		drawing = false;
	}
	private: System::Void button2_Click(System::Object^ sender, System::EventArgs^ e) {
		//Çizim yapılan 'bitmap'i beyaza boyama /silme gibi düşün
		Graphics^ g = Graphics::FromImage(canvas);
		g->Clear(Color::Black); //tuvali temizle
		pictureBox1->Invalidate(); //ekranda güncelle
		delete g;
	}
	

	// AGIN EGİTİMİ
	private: void TrainNetwork() {
		if (train_inputs == nullptr) return;

		// --- SENARYO 1: Checkbox İşaretli DEĞİLSE (Normal MLP - Madde 3) ---
		if (!checkBoxAE->Checked) {

			if (nn) delete nn;
			// 784 Giriş -> 128 Gizli -> 10 Çıkış
			nn = new NeuralNetwork(784, 128, 10, 0.1);

			double target[10];
			int epochs = 50;

			this->chart1->Series[0]->Points->Clear();
			this->chart1->ChartAreas[0]->AxisY->Title = "Eğitim Hatası";

			for (int e = 0; e < epochs; e++) {
				double epochError = 0.0;
				for (int i = 0; i < TRAIN_SIZE; i++) {
					// Hedef dizisini sıfırla ve doğru rakamı 1 yap
					for (int k = 0; k < 10; k++) target[k] = 0.0;
					target[train_labels[i]] = 1.0;

					// Grafik için hata say
					int tahmin = nn->predict(train_inputs[i]);
					if (tahmin != train_labels[i]) epochError += 1.0;

					// Eğit
					nn->train(train_inputs[i], target);
				}
				this->chart1->Series[0]->Points->AddXY(e, epochError);

				if (e % 5 == 0) {
					this->Text = "Normal MLP Eğitiliyor: Epoch " + e;
					Application::DoEvents();
				}
			}
			MessageBox::Show("Normal (Madde 3) Eğitimi Tamamlandı!");
			CalculateTestAccuracy();
		}

		// --- SENARYO 2: Checkbox İŞARETLİ İSE (Autoencoder + MLP - Madde 4) ---
		else {
			// A) ÖNCE AUTOENCODER EĞİTİMİ (Görüntüyü Sıkıştırmayı Öğrenir)
			// Giriş: 784, Gizli: 64 (Sıkıştırma), Çıkış: 784 (Girişin aynısı)
			if (ae_net) delete ae_net;
			ae_net = new NeuralNetwork(784, 64, 784, 0.1);

			int ae_epochs = 50;
			this->chart1->Series[0]->Points->Clear();
			this->chart1->ChartAreas[0]->AxisY->Title = "AE Hatası (MSE)";

			// Kullanıcıya bilgi verelim
			MessageBox::Show("Autoencoder eğitimi başlıyor... (Bu biraz sürebilir)");

			for (int e = 0; e < ae_epochs; e++) {
				// Autoencoder eğitimi: Hedef (Target) = Giriş (Input)
				for (int i = 0; i < TRAIN_SIZE; i++) {
					ae_net->train(train_inputs[i], train_inputs[i]);
				}
				this->Text = "Autoencoder Eğitiliyor: Epoch " + e;
				Application::DoEvents();
			}

			// B) ŞİMDİ HİBRİT SINIFLANDIRICIYI EĞİT (Sıkıştırılmış Veriyle)
			// Giriş artık 784 değil, AE'nin gizli katmanı olan 64!
			if (nn) delete nn;
			nn = new NeuralNetwork(64, 32, 10, 0.1); // Giriş boyutu 64 oldu!

			this->chart1->Series[0]->Points->Clear(); // Grafiği temizle, sınıflandırma hatasını çizelim
			this->chart1->ChartAreas[0]->AxisY->Title = "Hibrit Model Hatası";

			double target[10];
			int mlp_epochs = 50;

			for (int e = 0; e < mlp_epochs; e++) {
				double epochError = 0.0;
				for (int i = 0; i < TRAIN_SIZE; i++) {
					for (int k = 0; k < 10; k++) target[k] = 0.0;
					target[train_labels[i]] = 1.0;

					// ADIM 1: Resmi Autoencoder'a ver, sıkıştırılmış halini al (Feature Extraction)
					double* features = ae_net->getHiddenLayerOutputs(train_inputs[i]);

					// ADIM 2: Bu özellikleri MLP'ye verip eğit
					nn->train(features, target);

					// Grafik için hata say
					int tahmin = nn->predict(features);
					if (tahmin != train_labels[i]) epochError += 1.0;
				}
				this->chart1->Series[0]->Points->AddXY(e, epochError);

				if (e % 5 == 0) {
					this->Text = "Hibrit Model Eğitiliyor: Epoch " + e;
					Application::DoEvents();
				}
			}
			MessageBox::Show("Autoencoder + MLP Modeli (Madde 4) Eğitildi!");
			CalculateTestAccuracy();
		}
	}

	
	// CSV dosyasını DENGELİ okur (Her rakamdan eşit sayıda almaya çalışır)
	private: void LoadBalancedData(const char* filename) {
		FILE* file;
		fopen_s(&file, filename, "r");
		if (!file) {
			MessageBox::Show("CSV dosyası bulunamadı! Yolunu kontrol et.");
			return;
		}

		// Bellek ayır (1000 adet veri için)
		train_inputs = new double* [TRAIN_SIZE];
		train_labels = new int[TRAIN_SIZE];
		for (int i = 0; i < TRAIN_SIZE; i++) {
			train_inputs[i] = new double[784];
		}

		char line[10000]; // Uzun satırlar için geniş tampon
		fgets(line, sizeof(line), file); // Başlık satırını (label, pixel0...) atla

		int counts[10] = { 0 }; // Hangi rakamdan kaç tane aldık? (0-9 arası)
		int totalLoaded = 0;

		// Dosyayı satır satır oku
		while (fgets(line, sizeof(line), file) && totalLoaded < TRAIN_SIZE) {
			// Satırı kopyala (strtok orijinali bozar)
			char lineCopy[10000];
			strcpy(lineCopy, line);

			// İlk token etikettir (Label)
			char* token = strtok(lineCopy, ",");
			int label = atoi(token);   //stringi int e cevir

			// KURAL: Her rakamdan en fazla 100 tane al (10 rakam * 100 = 1000 veri)
			if (counts[label] < (TRAIN_SIZE / 10)) {

				train_labels[totalLoaded] = label;

				// Pikselleri oku
				int pixelIndex = 0;
				token = strtok(NULL, ","); // Sonraki virgüle geç

				while (token != NULL && pixelIndex < 784) {
					// 0-255 arasını 0.0-1.0 arasına sıkıştır
					train_inputs[totalLoaded][pixelIndex] = atof(token) / 255.0;    //Normalizasyon
					token = strtok(NULL, ",");
					pixelIndex++;
				}

				counts[label]++;
				totalLoaded++;
			}
		}

		fclose(file);

		// Bilgi mesajı (Hangi rakamdan kaç tane alındı?)
		String^ msg = "Veri Yüklendi:\n";
		for (int i = 0; i < 10; i++) {
			msg += "Rakam " + i + ": " + counts[i] + " adet\n";
		}
		MessageBox::Show(msg);
	}

		   // Test verisini yükle (Her rakamdan 10 tane)
	private: void LoadTestData(const char* filename) {
		FILE* file;
		fopen_s(&file, filename, "r");
		if (!file) return;

		// Bellek ayır
		test_inputs = new double* [TEST_SIZE];
		test_labels = new int[TEST_SIZE];
		for (int i = 0; i < TEST_SIZE; i++) test_inputs[i] = new double[784];

		char line[10000];
		fgets(line, sizeof(line), file); // Başlığı atla

		int counts[10] = { 0 };
		int totalLoaded = 0;

		while (fgets(line, sizeof(line), file) && totalLoaded < TEST_SIZE) {
			char lineCopy[10000];
			strcpy(lineCopy, line);
			char* token = strtok(lineCopy, ",");
			int label = atoi(token);

			// KURAL: Her rakamdan 10 tane al
			if (counts[label] < (TEST_SIZE / 10)) {
				test_labels[totalLoaded] = label;
				token = strtok(NULL, ",");
				int p = 0;
				while (token && p < 784) {
					test_inputs[totalLoaded][p] = atof(token) / 255.0;
					token = strtok(NULL, ",");
					p++;
				}
				counts[label]++;
				totalLoaded++;
			}
		}
		fclose(file);
	}

		   // Test verisi üzerinde başarı oranını hesapla
	private: void CalculateTestAccuracy() {
		if (test_inputs == nullptr) return;

		int dogruSayisi = 0;
		for (int i = 0; i < TEST_SIZE; i++) {
			int tahmin = -1;

			if (checkBoxAE->Checked && ae_net != nullptr) {
				// AE Modu: Önce sıkıştır, sonra tahmin et
				double* features = ae_net->getHiddenLayerOutputs(test_inputs[i]);
				tahmin = nn->predict(features);
			}
			else {
				// Normal Mod
				tahmin = nn->predict(test_inputs[i]);
			}

			if (tahmin == test_labels[i]) {
				dogruSayisi++;
			}
		}

		double basari = ((double)dogruSayisi / TEST_SIZE) * 100.0;
		MessageBox::Show("Test Veri Seti Başarısı: %" + basari.ToString("0.00"));
	}


private: System::Void button3_Click(System::Object^ sender, System::EventArgs^ e) {
	CalculateTestAccuracy();
}
private: System::Void btnEgit_Click(System::Object^ sender, System::EventArgs^ e) {
	TrainNetwork();
}
};
}
