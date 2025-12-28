#pragma once
#using <System.Windows.Forms.DataVisualization.dll>
#include <iostream>
#include <fstream>
#include <string>
#include "Network.h"
#include "Process.h"
#include "pch.h"

namespace CppCLRWinformsProjekt {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::IO;
	using namespace System::Windows::Forms::DataVisualization::Charting;

	/// <summary>
	/// Zusammenfassung f�r Form1
	/// </summary>
	public ref class Form1 : public System::Windows::Forms::Form
	{
	public:
		Form1(void)
		{
			InitializeComponent();

			//
			//TODO: Konstruktorcode hier hinzuf�gen.
			//
		}

	protected:
		/// <summary>
		/// Verwendete Ressourcen bereinigen.
		/// </summary>
		~Form1()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::PictureBox^ pictureBox1;
	protected:
	private: System::Windows::Forms::GroupBox^ groupBox1;
	private: System::Windows::Forms::Button^ Set_Net;

	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::ComboBox^ ClassCountBox;

	private: System::Windows::Forms::GroupBox^ groupBox2;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::ComboBox^ ClassNoBox;

	private: System::Windows::Forms::Label^ label3;

	private:
		/// <summary>
		/// User Defined Variables
		int  class_count = 0, numSample = 0, inputDim = 2; //iki boyutlu veri i�in
		float *Samples, *targets, *Weights, *bias;
		float* mean, * std;  // Bunları ekleyin
		//Çok katmanlı ağ için
		MultiLayerNetwork* multiLayerNet;
		bool isMultiLayer;		//Ağ tipini belirlemek için

		

	private: System::Windows::Forms::MenuStrip^ menuStrip1;
	private: System::Windows::Forms::ToolStripMenuItem^ fileToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ readDataToolStripMenuItem;
	private: System::Windows::Forms::OpenFileDialog^ openFileDialog1;

	private: System::Windows::Forms::ToolStripMenuItem^ saveDataToolStripMenuItem;
	private: System::Windows::Forms::SaveFileDialog^ saveFileDialog1;
	private: System::Windows::Forms::ToolStripMenuItem^ processToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ trainingToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ testingToolStripMenuItem;
	private: System::Windows::Forms::DataVisualization::Charting::Chart^ chart2;
	private: System::Windows::Forms::ToolStripMenuItem^ regressionToolStripMenuItem;
	private: System::Windows::Forms::GroupBox^ groupBox3;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::TextBox^ layerCountBox;
	private: System::Windows::Forms::TextBox^ momentumBox;


	private: System::Windows::Forms::TextBox^ neuronsPerLayerBox;
	private: System::Windows::Forms::TextBox^ learningRateBox;
	private: System::Windows::Forms::Button^ testMultiLayerBtn;

	private: System::Windows::Forms::Button^ trainMultiLayerBtn;
	private: System::Windows::Forms::Button^ createMultiLayerBtn;
	private: System::Windows::Forms::CheckBox^ useMomentumCheckBox;
	private: System::Windows::Forms::TextBox^ textBox1;
	private: System::Windows::Forms::CheckBox^ regressionCheckBox;




	



		   /// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Erforderliche Methode f�r die Designerunterst�tzung.
		/// Der Inhalt der Methode darf nicht mit dem Code-Editor ge�ndert werden.
		/// </summary>
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataVisualization::Charting::ChartArea^ chartArea1 = (gcnew System::Windows::Forms::DataVisualization::Charting::ChartArea());
			System::Windows::Forms::DataVisualization::Charting::Legend^ legend1 = (gcnew System::Windows::Forms::DataVisualization::Charting::Legend());
			System::Windows::Forms::DataVisualization::Charting::Series^ series1 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->groupBox1 = (gcnew System::Windows::Forms::GroupBox());
			this->Set_Net = (gcnew System::Windows::Forms::Button());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->ClassCountBox = (gcnew System::Windows::Forms::ComboBox());
			this->groupBox2 = (gcnew System::Windows::Forms::GroupBox());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->ClassNoBox = (gcnew System::Windows::Forms::ComboBox());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
			this->fileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->readDataToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->saveDataToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->processToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->trainingToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->testingToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->regressionToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->openFileDialog1 = (gcnew System::Windows::Forms::OpenFileDialog());
			this->saveFileDialog1 = (gcnew System::Windows::Forms::SaveFileDialog());
			this->chart2 = (gcnew System::Windows::Forms::DataVisualization::Charting::Chart());
			this->groupBox3 = (gcnew System::Windows::Forms::GroupBox());
			this->useMomentumCheckBox = (gcnew System::Windows::Forms::CheckBox());
			this->testMultiLayerBtn = (gcnew System::Windows::Forms::Button());
			this->trainMultiLayerBtn = (gcnew System::Windows::Forms::Button());
			this->createMultiLayerBtn = (gcnew System::Windows::Forms::Button());
			this->learningRateBox = (gcnew System::Windows::Forms::TextBox());
			this->momentumBox = (gcnew System::Windows::Forms::TextBox());
			this->neuronsPerLayerBox = (gcnew System::Windows::Forms::TextBox());
			this->layerCountBox = (gcnew System::Windows::Forms::TextBox());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->regressionCheckBox = (gcnew System::Windows::Forms::CheckBox());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			this->groupBox1->SuspendLayout();
			this->groupBox2->SuspendLayout();
			this->menuStrip1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chart2))->BeginInit();
			this->groupBox3->SuspendLayout();
			this->SuspendLayout();
			// 
			// pictureBox1
			// 
			this->pictureBox1->BackColor = System::Drawing::SystemColors::ButtonHighlight;
			this->pictureBox1->Location = System::Drawing::Point(12, 43);
			this->pictureBox1->Margin = System::Windows::Forms::Padding(4);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(800, 600);
			this->pictureBox1->TabIndex = 0;
			this->pictureBox1->TabStop = false;
			this->pictureBox1->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &Form1::pictureBox1_Paint);
			this->pictureBox1->MouseClick += gcnew System::Windows::Forms::MouseEventHandler(this, &Form1::pictureBox1_MouseClick);
			// 
			// groupBox1
			// 
			this->groupBox1->Controls->Add(this->Set_Net);
			this->groupBox1->Controls->Add(this->label1);
			this->groupBox1->Controls->Add(this->ClassCountBox);
			this->groupBox1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->groupBox1->Location = System::Drawing::Point(830, 43);
			this->groupBox1->Margin = System::Windows::Forms::Padding(4);
			this->groupBox1->Name = L"groupBox1";
			this->groupBox1->Padding = System::Windows::Forms::Padding(4);
			this->groupBox1->Size = System::Drawing::Size(267, 123);
			this->groupBox1->TabIndex = 1;
			this->groupBox1->TabStop = false;
			this->groupBox1->Text = L"Network Architecture";
			// 
			// Set_Net
			// 
			this->Set_Net->Location = System::Drawing::Point(13, 75);
			this->Set_Net->Margin = System::Windows::Forms::Padding(4);
			this->Set_Net->Name = L"Set_Net";
			this->Set_Net->Size = System::Drawing::Size(175, 41);
			this->Set_Net->TabIndex = 2;
			this->Set_Net->Text = L"Network Setting";
			this->Set_Net->UseVisualStyleBackColor = true;
			this->Set_Net->Click += gcnew System::EventHandler(this, &Form1::Set_Net_Click);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(144, 28);
			this->label1->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(88, 17);
			this->label1->TabIndex = 1;
			this->label1->Text = L"Sinif Sayisi";
			// 
			// ClassCountBox
			// 
			this->ClassCountBox->FormattingEnabled = true;
			this->ClassCountBox->Items->AddRange(gcnew cli::array< System::Object^  >(7) { L"1", L"2", L"3", L"4", L"5", L"6", L"7" });
			this->ClassCountBox->Location = System::Drawing::Point(13, 25);
			this->ClassCountBox->Margin = System::Windows::Forms::Padding(4);
			this->ClassCountBox->Name = L"ClassCountBox";
			this->ClassCountBox->Size = System::Drawing::Size(108, 25);
			this->ClassCountBox->TabIndex = 0;
			this->ClassCountBox->Text = L"1";
			// 
			// groupBox2
			// 
			this->groupBox2->Controls->Add(this->label2);
			this->groupBox2->Controls->Add(this->ClassNoBox);
			this->groupBox2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->groupBox2->Location = System::Drawing::Point(830, 180);
			this->groupBox2->Margin = System::Windows::Forms::Padding(4);
			this->groupBox2->Name = L"groupBox2";
			this->groupBox2->Padding = System::Windows::Forms::Padding(4);
			this->groupBox2->Size = System::Drawing::Size(253, 75);
			this->groupBox2->TabIndex = 2;
			this->groupBox2->TabStop = false;
			this->groupBox2->Text = L"Data Collection";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(131, 28);
			this->label2->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(102, 17);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Ornek Etiketi";
			// 
			// ClassNoBox
			// 
			this->ClassNoBox->FormattingEnabled = true;
			this->ClassNoBox->Items->AddRange(gcnew cli::array< System::Object^  >(9) {
				L"1", L"2", L"3", L"4", L"5", L"6", L"7", L"8",
					L"9"
			});
			this->ClassNoBox->Location = System::Drawing::Point(9, 25);
			this->ClassNoBox->Margin = System::Windows::Forms::Padding(4);
			this->ClassNoBox->Name = L"ClassNoBox";
			this->ClassNoBox->Size = System::Drawing::Size(99, 25);
			this->ClassNoBox->TabIndex = 0;
			this->ClassNoBox->Text = L"1";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(830, 280);
			this->label3->Margin = System::Windows::Forms::Padding(4, 0, 4, 0);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(44, 16);
			this->label3->TabIndex = 3;
			this->label3->Text = L"label3";
			// 
			// menuStrip1
			// 
			this->menuStrip1->ImageScalingSize = System::Drawing::Size(20, 20);
			this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->fileToolStripMenuItem,
					this->processToolStripMenuItem
			});
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = L"menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(1600, 28);
			this->menuStrip1->TabIndex = 4;
			this->menuStrip1->Text = L"menuStrip1";
			// 
			// fileToolStripMenuItem
			// 
			this->fileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->readDataToolStripMenuItem,
					this->saveDataToolStripMenuItem
			});
			this->fileToolStripMenuItem->Name = L"fileToolStripMenuItem";
			this->fileToolStripMenuItem->Size = System::Drawing::Size(46, 24);
			this->fileToolStripMenuItem->Text = L"File";
			// 
			// readDataToolStripMenuItem
			// 
			this->readDataToolStripMenuItem->Name = L"readDataToolStripMenuItem";
			this->readDataToolStripMenuItem->Size = System::Drawing::Size(164, 26);
			this->readDataToolStripMenuItem->Text = L"Read_Data";
			this->readDataToolStripMenuItem->Click += gcnew System::EventHandler(this, &Form1::readDataToolStripMenuItem_Click);
			// 
			// saveDataToolStripMenuItem
			// 
			this->saveDataToolStripMenuItem->Name = L"saveDataToolStripMenuItem";
			this->saveDataToolStripMenuItem->Size = System::Drawing::Size(164, 26);
			this->saveDataToolStripMenuItem->Text = L"Save_Data";
			this->saveDataToolStripMenuItem->Click += gcnew System::EventHandler(this, &Form1::saveDataToolStripMenuItem_Click);
			// 
			// processToolStripMenuItem
			// 
			this->processToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
				this->trainingToolStripMenuItem,
					this->testingToolStripMenuItem, this->regressionToolStripMenuItem
			});
			this->processToolStripMenuItem->Name = L"processToolStripMenuItem";
			this->processToolStripMenuItem->Size = System::Drawing::Size(72, 24);
			this->processToolStripMenuItem->Text = L"Process";
			// 
			// trainingToolStripMenuItem
			// 
			this->trainingToolStripMenuItem->Name = L"trainingToolStripMenuItem";
			this->trainingToolStripMenuItem->Size = System::Drawing::Size(164, 26);
			this->trainingToolStripMenuItem->Text = L"Training";
			this->trainingToolStripMenuItem->Click += gcnew System::EventHandler(this, &Form1::trainingToolStripMenuItem_Click_1);
			// 
			// testingToolStripMenuItem
			// 
			this->testingToolStripMenuItem->Name = L"testingToolStripMenuItem";
			this->testingToolStripMenuItem->Size = System::Drawing::Size(164, 26);
			this->testingToolStripMenuItem->Text = L"Testing";
			this->testingToolStripMenuItem->Click += gcnew System::EventHandler(this, &Form1::testingToolStripMenuItem_Click);
			// 
			// regressionToolStripMenuItem
			// 
			this->regressionToolStripMenuItem->Name = L"regressionToolStripMenuItem";
			this->regressionToolStripMenuItem->Size = System::Drawing::Size(164, 26);
			this->regressionToolStripMenuItem->Text = L"Regression";
			this->regressionToolStripMenuItem->Click += gcnew System::EventHandler(this, &Form1::regressionToolStripMenuItem_Click);
			// 
			// openFileDialog1
			// 
			this->openFileDialog1->FileName = L"openFileDialog1";
			// 
			// chart2
			// 
			chartArea1->Name = L"ChartArea1";
			this->chart2->ChartAreas->Add(chartArea1);
			legend1->Name = L"Legend1";
			this->chart2->Legends->Add(legend1);
			this->chart2->Location = System::Drawing::Point(830, 329);
			this->chart2->Name = L"chart2";
			series1->ChartArea = L"ChartArea1";
			series1->Legend = L"Legend1";
			series1->Name = L"Series1";
			this->chart2->Series->Add(series1);
			this->chart2->Size = System::Drawing::Size(380, 239);
			this->chart2->TabIndex = 7;
			this->chart2->Text = L"chart2";
			this->chart2->Click += gcnew System::EventHandler(this, &Form1::chart2_Click);
			// 
			// groupBox3
			// 
			this->groupBox3->BackColor = System::Drawing::SystemColors::ActiveCaption;
			this->groupBox3->Controls->Add(this->regressionCheckBox);
			this->groupBox3->Controls->Add(this->useMomentumCheckBox);
			this->groupBox3->Controls->Add(this->testMultiLayerBtn);
			this->groupBox3->Controls->Add(this->trainMultiLayerBtn);
			this->groupBox3->Controls->Add(this->createMultiLayerBtn);
			this->groupBox3->Controls->Add(this->learningRateBox);
			this->groupBox3->Controls->Add(this->momentumBox);
			this->groupBox3->Controls->Add(this->neuronsPerLayerBox);
			this->groupBox3->Controls->Add(this->layerCountBox);
			this->groupBox3->Controls->Add(this->label7);
			this->groupBox3->Controls->Add(this->label6);
			this->groupBox3->Controls->Add(this->label5);
			this->groupBox3->Controls->Add(this->label4);
			this->groupBox3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->groupBox3->Location = System::Drawing::Point(1100, 43);
			this->groupBox3->Name = L"groupBox3";
			this->groupBox3->Size = System::Drawing::Size(376, 280);
			this->groupBox3->TabIndex = 8;
			this->groupBox3->TabStop = false;
			this->groupBox3->Text = L"Çok Katman Bilgileri";
			this->groupBox3->Enter += gcnew System::EventHandler(this, &Form1::groupBox3_Enter);
			// 
			// useMomentumCheckBox
			// 
			this->useMomentumCheckBox->AutoSize = true;
			this->useMomentumCheckBox->Location = System::Drawing::Point(211, 188);
			this->useMomentumCheckBox->Name = L"useMomentumCheckBox";
			this->useMomentumCheckBox->Size = System::Drawing::Size(165, 22);
			this->useMomentumCheckBox->TabIndex = 20;
			this->useMomentumCheckBox->Text = L"Momentum Kullan";
			this->useMomentumCheckBox->UseVisualStyleBackColor = true;
			this->useMomentumCheckBox->CheckedChanged += gcnew System::EventHandler(this, &Form1::checkBox1_CheckedChanged);
			// 
			// testMultiLayerBtn
			// 
			this->testMultiLayerBtn->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->testMultiLayerBtn->Location = System::Drawing::Point(6, 218);
			this->testMultiLayerBtn->Name = L"testMultiLayerBtn";
			this->testMultiLayerBtn->Size = System::Drawing::Size(205, 30);
			this->testMultiLayerBtn->TabIndex = 19;
			this->testMultiLayerBtn->Text = L"Çok Katmanlı Test";
			this->testMultiLayerBtn->UseVisualStyleBackColor = true;
			this->testMultiLayerBtn->Click += gcnew System::EventHandler(this, &Form1::testMultiLayerBtn_Click);
			// 
			// trainMultiLayerBtn
			// 
			this->trainMultiLayerBtn->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->trainMultiLayerBtn->Location = System::Drawing::Point(6, 188);
			this->trainMultiLayerBtn->Name = L"trainMultiLayerBtn";
			this->trainMultiLayerBtn->Size = System::Drawing::Size(205, 30);
			this->trainMultiLayerBtn->TabIndex = 18;
			this->trainMultiLayerBtn->Text = L"Çok Katmanlı Eğitim Başlat";
			this->trainMultiLayerBtn->UseVisualStyleBackColor = true;
			this->trainMultiLayerBtn->Click += gcnew System::EventHandler(this, &Form1::trainMultiLayerBtn_Click);
			// 
			// createMultiLayerBtn
			// 
			this->createMultiLayerBtn->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->createMultiLayerBtn->Location = System::Drawing::Point(6, 148);
			this->createMultiLayerBtn->Name = L"createMultiLayerBtn";
			this->createMultiLayerBtn->Size = System::Drawing::Size(205, 34);
			this->createMultiLayerBtn->TabIndex = 17;
			this->createMultiLayerBtn->Text = L"Çok Katmanlı Ağ Oluştur";
			this->createMultiLayerBtn->UseVisualStyleBackColor = true;
			this->createMultiLayerBtn->Click += gcnew System::EventHandler(this, &Form1::createMultiLayerBtn_Click);
			// 
			// learningRateBox
			// 
			this->learningRateBox->Location = System::Drawing::Point(10, 115);
			this->learningRateBox->Name = L"learningRateBox";
			this->learningRateBox->Size = System::Drawing::Size(100, 24);
			this->learningRateBox->TabIndex = 16;
			this->learningRateBox->TextChanged += gcnew System::EventHandler(this, &Form1::textBox5_TextChanged);
			// 
			// momentumBox
			// 
			this->momentumBox->Location = System::Drawing::Point(10, 85);
			this->momentumBox->Name = L"momentumBox";
			this->momentumBox->Size = System::Drawing::Size(100, 24);
			this->momentumBox->TabIndex = 15;
			// 
			// neuronsPerLayerBox
			// 
			this->neuronsPerLayerBox->Location = System::Drawing::Point(10, 55);
			this->neuronsPerLayerBox->Name = L"neuronsPerLayerBox";
			this->neuronsPerLayerBox->Size = System::Drawing::Size(100, 24);
			this->neuronsPerLayerBox->TabIndex = 14;
			// 
			// layerCountBox
			// 
			this->layerCountBox->Location = System::Drawing::Point(10, 25);
			this->layerCountBox->Name = L"layerCountBox";
			this->layerCountBox->Size = System::Drawing::Size(100, 24);
			this->layerCountBox->TabIndex = 13;
			this->layerCountBox->TextChanged += gcnew System::EventHandler(this, &Form1::textBox2_TextChanged);
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->label7->Location = System::Drawing::Point(122, 121);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(126, 18);
			this->label7->TabIndex = 12;
			this->label7->Text = L"Öğrenme Oranları";
			this->label7->Click += gcnew System::EventHandler(this, &Form1::label7_Click);
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->label6->Location = System::Drawing::Point(122, 91);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(84, 18);
			this->label6->TabIndex = 11;
			this->label6->Text = L"Momentum";
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->label5->Location = System::Drawing::Point(122, 61);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(101, 18);
			this->label5->TabIndex = 10;
			this->label5->Text = L"Nöron Sayıları";
			this->label5->Click += gcnew System::EventHandler(this, &Form1::label5_Click);
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(162)));
			this->label4->Location = System::Drawing::Point(122, 27);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(102, 18);
			this->label4->TabIndex = 9;
			this->label4->Text = L"Katman Sayısı";
			// 
			// textBox1
			// 
			this->textBox1->Location = System::Drawing::Point(1258, 330);
			this->textBox1->Margin = System::Windows::Forms::Padding(4);
			this->textBox1->Multiline = true;
			this->textBox1->Name = L"textBox1";
			this->textBox1->Size = System::Drawing::Size(282, 238);
			this->textBox1->TabIndex = 5;
			// 
			// regressionCheckBox
			// 
			this->regressionCheckBox->AutoSize = true;
			this->regressionCheckBox->Location = System::Drawing::Point(218, 223);
			this->regressionCheckBox->Name = L"regressionCheckBox";
			this->regressionCheckBox->Size = System::Drawing::Size(158, 22);
			this->regressionCheckBox->TabIndex = 21;
			this->regressionCheckBox->Text = L"Regresyon modu";
			this->regressionCheckBox->UseVisualStyleBackColor = true;
			this->regressionCheckBox->CheckedChanged += gcnew System::EventHandler(this, &Form1::checkBox1_CheckedChanged_1);
			// 
			// Form1
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1600, 900);
			this->Controls->Add(this->groupBox3);
			this->Controls->Add(this->chart2);
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->groupBox2);
			this->Controls->Add(this->groupBox1);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->menuStrip1);
			this->MainMenuStrip = this->menuStrip1;
			this->Margin = System::Windows::Forms::Padding(4);
			this->Name = L"Form1";
			this->Text = L"Form1";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			this->groupBox1->ResumeLayout(false);
			this->groupBox1->PerformLayout();
			this->groupBox2->ResumeLayout(false);
			this->groupBox2->PerformLayout();
			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chart2))->EndInit();
			this->groupBox3->ResumeLayout(false);
			this->groupBox3->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}


		void draw_sample(int temp_x, int temp_y, int label) {
			Pen^ pen;// = gcnew Pen(Color::Black, 3.0f);
			switch (label) {
			case 0: pen = gcnew Pen(Color::Black, 3.0f); break;
			case 1: pen = gcnew Pen(Color::Red, 3.0f); break;
			case 2: pen = gcnew Pen(Color::Blue, 3.0f); break;
			case 3: pen = gcnew Pen(Color::Green, 3.0f); break;
			case 4: pen = gcnew Pen(Color::Yellow, 3.0f); break;
			case 5: pen = gcnew Pen(Color::Orange, 3.0f); break;
			default: pen = gcnew Pen(Color::YellowGreen, 3.0f);
			}//switch
			pictureBox1->CreateGraphics()->DrawLine(pen, temp_x - 5, temp_y, temp_x + 5, temp_y);
			pictureBox1->CreateGraphics()->DrawLine(pen, temp_x, temp_y - 5, temp_x, temp_y + 5);
		}//draw_sample

		void LineCiz(float* W, float* bias, int Width, int Height) {
			// Önce mevcut görüntüyü al (eksenler ve noktalar silinmesin)
			Bitmap^ surface = gcnew Bitmap(pictureBox1->Image ? pictureBox1->Image : gcnew Bitmap(pictureBox1->Width, pictureBox1->Height));

			Color c = Color::FromArgb(255, 0, 0); // Kırmızı
			int kalin = 2;

			for (int i = 0; i < Width; i++) {
				// Normalize koordinattan ekran koordinatına dönüşüm
				float x_normalized = (float(i) / float(Width)) * 2.0f - 1.0f; // [-1, 1] pc ekran pikselini normalize edip +1,-1 aralığına getiriyor
				float y_normalized = W[0] * x_normalized + bias[0]; // y = w*x + b (Doğru denklemi)

				// Ekran koordinatlarına dönüştür
				int x_screen = i;
				int y_screen = Height / 2 - (int)(y_normalized * Height / 2); //+1,-1 değerini pc aralığına geri döndürüyor

				if ((y_screen >= 0) && (y_screen < Height)) {
					for (int j = 0; j < kalin; j++) {
						if (y_screen + j < Height)
							surface->SetPixel(x_screen, y_screen + j, c);
					}
				}
			}
			pictureBox1->Image = surface;
		}//LineCiz


        #pragma endregion
	    private: System::Void pictureBox1_MouseClick(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
			if( class_count == 0)
				MessageBox::Show("The Network Architeture should be firtly set up");
			else {
				float* x= new float[inputDim];
				int temp_x = (System::Convert::ToInt32(e->X));
				int temp_y = (System::Convert::ToInt32(e->Y));
				x[0] = float(temp_x - (pictureBox1->Width / 2));
				x[1] = float(pictureBox1->Height / 2 - temp_y);
				int label;
				int numLabel = Convert::ToInt32(ClassNoBox->Text);
				if (numLabel > class_count)
					MessageBox::Show("The class label cannot be greater than the maximum number of classes.");
				else {
					label = numLabel - 1; //D�g�ler 0 dan ba�lad���ndan, label de�eri 0 dan ba�lamas� i�in bir eksi�i al�nm��t�r
					if (numSample == 0) { //Dinamik al�nan ilk �rnek i�in sadece
						numSample = 1;  
						Samples = new float[numSample * inputDim]; 
						targets = new float[numSample];
						for (int i = 0; i < inputDim; i++)
							Samples[i] = x[i];
						targets[0] = float(label);
					}
					else {
						//Mevcut diziyi buyut
						numSample++;
						Samples = Add_Data(Samples, numSample, x, inputDim);
						targets = Add_Labels(targets, numSample, label);
					}//else
					draw_sample(temp_x, temp_y, label);
					label3->Text = "Samples Count: " + System::Convert::ToString(numSample);
					delete [] x; //Bellek sızıntısı engellenmiş oldu yoksa program çalıştıkca RAM şişerdi
				}//else of if 
			}//else
	    }//pictureMouseClick


        private: System::Void pictureBox1_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
			//Ana eksen do�rularini cizdir
			Pen^ pen = gcnew Pen(Color::Black, 3.0f);
			int center_width, center_height;
			center_width = (int)(pictureBox1->Width / 2);
			center_height = (int)(pictureBox1->Height / 2);
			e->Graphics->DrawLine(pen, center_width, 0, center_width, pictureBox1->Height);
			e->Graphics->DrawLine(pen, 0, center_height, pictureBox1->Width, center_height);
        }//pictureBox1_Paint  (Koordinat eksenini çizer)


        private: System::Void Set_Net_Click(System::Object^ sender, System::EventArgs^ e) {
			// Sınıf Sayısını alma ve karar verme
			class_count = Convert::ToInt32(ClassCountBox->Text);
			int numOutNeuron;
			if (class_count > 2)
				numOutNeuron = class_count;   // Çoklu sınıf
			else numOutNeuron = 1;			  // 2li sınıf (2 sınıfı ayırmak için 1 doğru yeterlı)

			//Bellek tahsisi
			Weights = new float[numOutNeuron * inputDim]; //(Nöron sayısı * Giriş boyutu), inputDim=2 boyutlu uzay
			bias = new float[numOutNeuron];				  //Her nöronun bir biası var

			//Rastgele baslatma
			if (class_count > 2) {
				Weights = init_array_random(class_count * inputDim);
				bias = init_array_random(class_count);
			}
			else {
				int numOutNeuron = 1;
				Weights = init_array_random(inputDim);
				bias = init_array_random(numOutNeuron);
			}
			Set_Net->Text = " Network is Ready : ";
        }//Set_Net


        private: System::Void readDataToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
			char** c = new char *[2];
			//Dosya yollarini belirleme ve okuma
			MessageBox::Show("Veri K�mesini Y�kleyin");
			c[0] = "../Data/Samples.txt";
			c[1] = "../Data/weights.txt";
			std::ifstream file;
			int num, w, h, Dim, label;
			file.open(c[0]); //Once sample dosyasini ac

			if (file.is_open()) {
				//MessageBox::Show("Dosya acildi");
				//Dim:veri boyutu(2)   num:sınıf sayisi  w,h:ekranin genislik ve yukseklik merkez noktalari
				file >> Dim>> w >> h >>num;
				textBox1->Text += "Dimension: "+ Convert::ToString(Dim) + "- Width: "+ Convert::ToString(w)+" - Height: "+ Convert::ToString(h)+ " - Number of Class: "+ Convert::ToString(num) +"\r\n";
				// Set network values
				class_count = num;
				inputDim = Dim;
				Weights = new float[class_count * inputDim];
				bias = new float[class_count];
				numSample = 0;
				float* x = new float[inputDim];
				//Verileri okuma dongusu
				while (!file.eof())
				{
					if (numSample == 0) { //ilk �rnek i�in sadece
						numSample = 1;
						//ilk ornek icin yer ayir
						Samples = new float[inputDim]; 
						targets = new float[numSample];
						for (int i = 0; i < inputDim; i++)
							   file>>Samples[i];
						file >> targets[0];
					}
					else {
						
						for (int i = 0; i < inputDim; i++)
							file >> x[i];
						file >> label;
						if (!file.eof()) {
							numSample++;
							//sonraki ornekler icin diziyi buyut (Add_Data)
							Samples = Add_Data(Samples, numSample, x, inputDim);
							targets = Add_Labels(targets, numSample, label);
						}
					}//else
				} //while
				delete[]x;
				file.close();
				//Ekrana geri çizme
				for (int i = 0; i < numSample; i++) {
					draw_sample(Samples[i*inputDim]+w, h-Samples[i*inputDim+1], targets[i]);
					for (int j = 0; j < inputDim; j++)
						textBox1->Text += Convert::ToString(Samples[i * inputDim + j]) + " ";
					textBox1->Text += Convert::ToString(targets[i]) + "\r\n";
				}
				//draw_sample(temp_x, temp_y, label);
				label3->Text = "Samples Count: " + System::Convert::ToString(numSample);
				MessageBox::Show("Dosya basari ile okundu");
			}//file.is_open
			else MessageBox::Show("Dosya acilamadi");
			//Get weights
			int Layer;
			file.open(c[1]);
			if (file.is_open()) {
				file >> Layer >> Dim >> num;
				class_count = num;
				inputDim = Dim;
				Weights = new float[class_count * inputDim];
				bias = new float[class_count];
				textBox1->Text += "Layer: " + Convert::ToString(Layer) + " Dimension: " + Convert::ToString(Dim) + " numClass:" + Convert::ToString(num) + "\r\n";
				while (!file.eof())
				{
					for (int i = 0; i < class_count; i++)
						for (int j = 0; j < inputDim; j++)
							file >> Weights[i * inputDim + j];	//Agirliklari oku
					for (int i = 0; i < class_count; i++)
						file >> bias[i];		//Biaslari oku
				}
				file.close();
			}//file.is_open
			delete[]c;
        }//Read_Data


        private: System::Void saveDataToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
			if (numSample != 0) {
				char** c = new char* [2];
				// Veri K�mesi yaz�lacak
				c[0] = "../Data/Samples.txt";
				c[1] = "../Data/weights.txt";
				std::ofstream ofs(c[0]);
				if (!ofs.bad()) {
					// Width,  Height, number of Class, data+label
					ofs <<inputDim<<" "<< pictureBox1->Width / 2 << " " << pictureBox1->Height / 2 <<" "<<class_count<< std::endl;
					for (int i = 0; i < numSample; i++) {
						for (int d = 0; d < inputDim; d++)
							ofs << Samples[i*inputDim+d] << " ";
						ofs << targets[i] << std::endl;
					}
					ofs.close();
				}
				else MessageBox::Show("Samples icin dosya acilamadi");
				std::ofstream file(c[1]);
				if (!file.bad()) {
					// #Layer Dimension numClass weights biases
					file << 1 <<" "<<inputDim << " " << class_count << std::endl;
					for (int k = 0; k < class_count*inputDim; k++) 
							file << Weights[k] << " ";
					file << std::endl;
					for (int k = 0; k < class_count; k++)
						file << bias[k] << " ";
					file.close();
				}
				else MessageBox::Show("Weight icin dosya acilamadi");
				delete[]c;	
			}
			else MessageBox::Show("At least one sample should be given");
        }//Save_Data

	    private: System::Void testingToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
			float* x = new float[inputDim];
			float* mean = new float[inputDim];
			float* std = new float[inputDim];
			//mean ve std tekrar hesaplaniyor
			Z_Score_Parameters(Samples, numSample, inputDim, mean, std);   //Tum veri setinin ortalamasını ve standart sapmasını tekrar hesaplar
			//MessageBox::Show("mean: "+System::Convert::ToString(mean[0])+ " "+ System::Convert::ToString(mean[1]));
			int num, temp_x, temp_y;
			Bitmap^ surface = gcnew Bitmap(pictureBox1->Width, pictureBox1->Height);
			pictureBox1->Image = surface;
			Color c;
			//Tum ekranı tarama(ic ice 2 donguyle ekranın sol ustunden sag altına kadar tarama yapar)
			for (int row = 0; row < pictureBox1->Height; row += 1) {
				for (int column = 0; column < pictureBox1->Width; column += 2) {
					//Koordinat donusumu (Ekran->Merkez)
					x[0] = (float)(column - (pictureBox1->Width / 2));
					x[1] = (float)((pictureBox1->Height / 2) - row);
					//Normalizasyon
					x[0] = (x[0] - mean[0]) / std[0];
					x[1] = (x[1] - mean[1]) / std[1];
					//Aga sorma (Forward Pass)
					num = Test_Forward(x, Weights, bias, class_count, inputDim);
					//MessageBox::Show("merhaba: class :" + System::Convert::ToString(numClass));
					//Pikseli boyama
					switch (num) {
					case 0: c = Color::FromArgb(0, 0, 0); break;
					case 1: c = Color::FromArgb(255, 0, 0); break;
					case 2: c = Color::FromArgb(0, 255, 0); break;
					case 3: c = Color::FromArgb(0, 0, 255); break;
					default: c = Color::FromArgb(0, 255, 255);
					}//switch
					surface->SetPixel(column, row, c);
				}//column
				//MessageBox::Show("merhaba2: class :" + System::Convert::ToString(numClass));
			}
			//Ornekleri Tekrar Ciziyoruz ki ekranda boyama ile beraber gozuksun
			Pen^ pen;// = gcnew Pen(Color::Black, 3.0f);
			MessageBox::Show("�rnekler cizilecek");
			for (int i = 0; i < numSample; i++) {
				switch (int(targets[i])) {
				case 0: pen = gcnew Pen(Color::Black, 3.0f); break;
				case 1: pen = gcnew Pen(Color::Red, 3.0f); break;
				case 2: pen = gcnew Pen(Color::Blue, 3.0f); break;
				case 3: pen = gcnew Pen(Color::Green, 3.0f); break;
				case 4: pen = gcnew Pen(Color::Yellow, 3.0f); break;
				case 5: pen = gcnew Pen(Color::Orange, 3.0f); break;
				default: pen = gcnew Pen(Color::YellowGreen, 3.0f);
				}//switch
				temp_x = int(Samples[i * inputDim]) + pictureBox1->Width / 2;
				temp_y = pictureBox1->Height / 2 - int(Samples[i * inputDim + 1]);
				pictureBox1->CreateGraphics()->DrawLine(pen, temp_x - 5, temp_y, temp_x + 5, temp_y);
				pictureBox1->CreateGraphics()->DrawLine(pen, temp_x, temp_y - 5, temp_x, temp_y + 5);
			}
			delete[] x;
			delete[] mean;
			delete[] std;
	    }//Testing

		//TEK KATMANLI AG EGITIMI
		private: System::Void trainingToolStripMenuItem_Click_1(System::Object^ sender, System::EventArgs^ e) {

			float learning_rate = 0.01f, Min_err = 0.01f;
			int Max_epoch = 999, epoch = 0;  // epoch'u initialize et
			//Max_epoch: Ağ veriyi en fazla kac kere gorsun(sonsuz donguye girmesin diye)
			//Min_err: Hata bu degerin altina duserse "yeterince ogrendim der ve durur.
			//learning_rate: adim buyuklugu (cok buyuk olursa ziplar, kucuk olursa ogrenemez)

			//Normalizasyon islemi
			float* norm_Samples = Z_Score_Norm(Samples, numSample, inputDim);

			// CLASS SAYISINA GÖRE FONKSİYON SEÇ
			float* err;
			if (class_count > 2) {
				err = train_multiclass(norm_Samples, numSample, targets, Weights, bias, inputDim, class_count, learning_rate, Min_err, Max_epoch, epoch);
			}
			else {
				err = train_fcn(norm_Samples, numSample, targets, Weights, bias, inputDim, learning_rate, Min_err, Max_epoch, epoch);
			}
			//err dizisi icine her epoch taki hata degerleri doner

			for (int i = 0; i < epoch; i++)
				chart2->Series["Series1"]->Points->AddXY(i, err[i]);

			// Belleği temizle
			delete[] err;
			delete[] norm_Samples;

			label3->Text = "Egitim tamamlandi!\n\n";
			label3->Text += "W1 = " + System::String::Format("{0:F4}", Weights[0]) + "\n";
			label3->Text += "W2 = " + System::String::Format("{0:F4}", Weights[1]) + "\n";
			label3->Text += "Bias = " + System::String::Format("{0:F4}", bias[0]);
		}


		private: System::Void chart2_Click(System::Object^ sender, System::EventArgs^ e) {
		}


	//TEK KATMANLI SINIFLANDIRMA
	private: System::Void regressionToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		if (class_count != 1) {
			MessageBox::Show("Regression için Class Count 1 olmalı!");
			return;
		}

		if (numSample < 2) {
			MessageBox::Show("En az 2 nokta gereklidir!");
			return;
		}

		MessageBox::Show("Regression başlıyor...");

		// 1. YENİ BİTMAP OLUŞTUR
		Bitmap^ bmp = gcnew Bitmap(pictureBox1->Width, pictureBox1->Height);
		Graphics^ g = Graphics::FromImage(bmp);
		g->Clear(Color::White); // Beyaz arkaplan

		// 2. EKSENLERİ ÇİZ
		Pen^ penEksen = gcnew Pen(Color::Black, 2.0f);
		int center_x = pictureBox1->Width / 2;
		int center_y = pictureBox1->Height / 2;

		g->DrawLine(penEksen, center_x, 0, center_x, pictureBox1->Height);
		g->DrawLine(penEksen, 0, center_y, pictureBox1->Width, center_y);

		// 3. NOKTALARI ÇİZ (Kırmızı)
		Pen^ penNokta = gcnew Pen(Color::Red, 3.0f);
		for (int i = 0; i < numSample; i++) {
			int x = int(Samples[i * 2]) + center_x;
			int y = center_y - int(Samples[i * 2 + 1]);

			// Artı şeklinde nokta çiz
			g->DrawLine(penNokta, x - 5, y, x + 5, y);
			g->DrawLine(penNokta, x, y - 5, x, y + 5);
		}

		// ==============================
		// 4. REGRESSION EĞİTİMİ
		// ================================
		delete[] Weights;
		delete[] bias;
		Weights = new float[1];
		bias = new float[1];
		Weights[0] = 0.0f;
		bias[0] = 0.0f;

		float learning_rate = 0.05f;
		int epochs = 1000;

		//Normalizasyon(egitim oncesi hazirlik
		float* normSamples = new float[numSample * 2];
		for (int i = 0; i < numSample; i++) {
			normSamples[i * 2] = Samples[i * 2] / (pictureBox1->Width / 2.0f);
			normSamples[i * 2 + 1] = Samples[i * 2 + 1] / (pictureBox1->Height / 2.0f);
		}

		//Aktivasyon fonksiyonları yok (sigmoid veya tanh) sadece w*x+b var cunku lineer bir dogru ariyoruzz
		// Gradient descent 
		for (int epoch = 0; epoch < epochs; epoch++) {
			float w_gradient = 0.0f;
			float b_gradient = 0.0f;

			for (int i = 0; i < numSample; i++) {
				float x = normSamples[i * 2];
				float y_gercek = normSamples[i * 2 + 1];
				float y_tahmin = Weights[0] * x + bias[0];

				float error = y_tahmin - y_gercek;
				w_gradient += error * x;	//turev hesabi
				b_gradient += error;
			}

			//Agirlik guncelleme
			Weights[0] -= learning_rate * (w_gradient / numSample);
			bias[0] -= learning_rate * (b_gradient / numSample);
		}

		// 5. DOĞRUYU ÇİZ (Mavi ve Kalın)
		Pen^ penDogru = gcnew Pen(Color::Blue, 3.0f);
		int x1 = 0;
		float y1_norm = Weights[0] * (-1.0f) + bias[0];
		int y1 = center_y - (int)(y1_norm * center_y);

		int x2 = pictureBox1->Width;
		float y2_norm = Weights[0] * (1.0f) + bias[0];
		int y2 = center_y - (int)(y2_norm * center_y);

		g->DrawLine(penDogru, x1, y1, x2, y2);

		// 6. BITMAP'I PICTUREBOX'A AT
		pictureBox1->Image = bmp;

		// 7. BİLGİLERİ GÖSTER
		label3->Text = "REGRESSION TAMAMLANDI!\n";
		label3->Text += "y = " + String::Format("{0:F3}", Weights[0]) + " * x + " + String::Format("{0:F3}", bias[0]) + "\n";
		label3->Text += "Nokta: " + numSample;

		textBox1->Text += "DOĞRU ÇİZİLDİ: (" + x1 + "," + y1 + ") to (" + x2 + "," + y2 + ")\r\n";
		textBox1->Text += "W=" + Weights[0] + ", bias=" + bias[0] + "\r\n";

		delete[] normSamples;
	}

	private: System::Void createMultiLayerBtn_Click(System::Object^ sender, System::EventArgs^ e) {
		try {
			// Mevcut çok katmanlı ağı temizle
			if (multiLayerNet) {
				freeMultiLayerNetwork(multiLayerNet);
				multiLayerNet = nullptr;
			}

			// Katman sayısını al
			int numLayers = Convert::ToInt32(layerCountBox->Text);

			// Nöron sayılarını parse et(kullanicinin virgulle girdigi metni parcalayip sayi dizisine cevirir
			String^ neuronsText = neuronsPerLayerBox->Text;
			array<String^>^ neuronStrings = neuronsText->Split(',');

			if (neuronStrings->Length != numLayers) {
				MessageBox::Show("Hata: Katman sayısı (" + numLayers +
					") ile nöron sayıları (" + neuronStrings->Length + ") uyuşmuyor!");
				return;
			}

			// Layer sizes array oluştur
			int* layerSizes = new int[numLayers];
			for (int i = 0; i < numLayers; i++) {
				layerSizes[i] = Convert::ToInt32(neuronStrings[i]);
			}

			// --- DÜZELTME 1: GİRİŞ KATMANI KONTROLÜ ---
		// Eğer Sınıf Sayısı 1 ise (Regresyon), giriş 1 olmalı.
		// Değilse (Sınıflandırma), giriş 2 (inputDim) olmalı.
			if (class_count == 1) {
				if (layerSizes[0] != 1) {
					MessageBox::Show("Hata: Regresyon (Tahminleme) için giriş katmanı nöron sayısı 1 olmalı!");
					delete[] layerSizes;
					return;
				}
			}
			else {
				if (layerSizes[0] != inputDim) {
					MessageBox::Show("Hata: Sınıflandırma için giriş katmanı nöron sayısı " + inputDim + " olmalı!");
					delete[] layerSizes;
					return;
				}
			}

			if (layerSizes[numLayers - 1] != class_count) {
				MessageBox::Show("Hata: Çıkış katmanı nöron sayısı sınıf sayısı (" + class_count + ") olmalı!");
				delete[] layerSizes;
				return;
			}

			// Momentum ve öğrenme oranını al -- NOKTA VİRGUL SORUNU ÇÖZÜLDÜ
			float momentum = 0.0f;
			if (useMomentumCheckBox->Checked) {
				momentum = (float)Convert::ToDouble(momentumBox->Text, System::Globalization::CultureInfo::InvariantCulture);
			}

			float learningRate = (float)Convert::ToDouble(learningRateBox->Text);

			// Aktivasyon tipi (basitçe ReLU kullanalım)
			int activationType = 0; // ReLU

			// COK KATMANLI AGI OLUSTUR
			multiLayerNet = createMultiLayerNetwork(numLayers, layerSizes, learningRate, momentum);
			isMultiLayer = true;

			// Bilgi mesajı
			String^ info = "Çok katmanlı ağ oluşturuldu!\n";
			info += "Katman Sayısı: " + numLayers + "\n";
			info += "Nöron Dağılımı: " + neuronsText + "\n";
			info += "Momentum: " + momentum + "\n";
			info += "Öğrenme Oranı: " + learningRate + "\n";
			

			MessageBox::Show(info);
			label3->Text = "Çok Katmanlı Ağ Hazır!";

			delete[] layerSizes;

		}
		catch (Exception^ ex) {
			MessageBox::Show("Hata: " + ex->Message + "\nLütfen geçerli değerler girin.");
		}
	}

private: System::Void trainMultiLayerBtn_Click(System::Object^ sender, System::EventArgs^ e) {
	if (!isMultiLayer || !multiLayerNet) { // Ag kurulmus mu ?
		MessageBox::Show("Önce çok katmanlı ağ oluşturmalısınız!");
		return;
	}
	if (numSample == 0) {
		MessageBox::Show("Eğitim için nokta eklemelisiniz!");
		return;
	}

	// Arayüzü dondurma, işlem yapıldığını göster
	this->Cursor = Cursors::WaitCursor;

	try {
		float learningRate = (float)Convert::ToDouble(learningRateBox->Text);
		float Min_err = 0.001f; // Hatayı biraz daha düşürdüm hassas olsun
		int Max_epoch = 10000;   // Epoch sayısını artırdım
		int epoch = 0;

		float* norm_Samples = Z_Score_Norm(Samples, numSample, inputDim);
		float* err = nullptr;

		// --- REGRESYON MU SINIFLANDIRMA MI? ---
		if (class_count == 1) {
			// REGRESYON İÇİN ÖZEL VERİ HAZIRLIĞI
			// Giriş (Input): Sadece X değerleri (norm_Samples içindeki çift indeksler 0, 2, 4...)
			// Hedef (Target): Sadece Y değerleri (norm_Samples içindeki tek indeksler 1, 3, 5...)

			float* regInputs = new float[numSample];
			float* regTargets = new float[numSample];

			for (int i = 0; i < numSample; i++) {
				regInputs[i] = norm_Samples[i * 2];     // X (Giriş)
				regTargets[i] = norm_Samples[i * 2 + 1]; // Y (Hedef)
			}

			// inputDim parametresini 1 olarak gönderiyoruz çünkü sadece X giriyor
			err = train_multilayer_regression(regInputs, numSample, regTargets,
				multiLayerNet, 1, learningRate, // Dikkat: inputDim yerine 1 yazdık
				Min_err, Max_epoch, epoch);

			delete[] regInputs;
			delete[] regTargets;
		}
		else {
			// SINIFLANDIRMA (Eski hali)
			err = train_multilayer_classification(norm_Samples, numSample, targets,
				multiLayerNet, inputDim, learningRate,
				Min_err, Max_epoch, epoch);
		}

		// --- GRAFİK ÇİZİMİ ---
		chart2->Series["Series1"]->Points->Clear(); // Önce temizle
		chart2->Series["Series1"]->ChartType = SeriesChartType::Line; // Çizgi grafik olsun
		chart2->Series["Series1"]->Color = Color::Blue;
		chart2->Series["Series1"]->BorderWidth = 2;

		// Eğer hata dizisi boş değilse çiz
		if (err != nullptr && epoch > 0) {
			for (int i = 0; i < epoch; i++) {
				chart2->Series["Series1"]->Points->AddXY(i, err[i]);
			}
			// Grafiği zorla yenile
			chart2->Update();
		}

		// Bilgilendirme
		label3->Text = "Eğitim Bitti!\n";
		label3->Text += "Epoch: " + epoch + "\n";
		if (epoch > 0)
			label3->Text += "Son Hata: " + String::Format("{0:F5}", err[epoch - 1]);

		delete[] err;
		delete[] norm_Samples;
	}
	catch (Exception^ ex) {
		MessageBox::Show("Hata: " + ex->Message);
	}
	finally {
		this->Cursor = Cursors::Default; // İmleci düzelt
	}
}

private: System::Void testMultiLayerBtn_Click(System::Object^ sender, System::EventArgs^ e) {
	if (!isMultiLayer || !multiLayerNet) {
		MessageBox::Show("Önce çok katmanlı ağ oluşturmalı ve eğitmelisiniz!");
		return;
	}

	float* x = new float[inputDim];
	float* mean = new float[inputDim];
	float* std = new float[inputDim];

	Z_Score_Parameters(Samples, numSample, inputDim, mean, std);

	Bitmap^ surface = gcnew Bitmap(pictureBox1->Width, pictureBox1->Height);
	// Hızlı erişim için
	int width = pictureBox1->Width;
	int height = pictureBox1->Height;
	int halfW = width / 2;
	int halfH = height / 2;

	// ==========================================================
	// AYRIM NOKTASI: REGRESYON MU, SINIFLANDIRMA MI?
	// ==========================================================

	// --- DURUM A: REGRESYON (Sınıf Sayısı 1 ise) ---
	if (class_count == 1) {
		Graphics^ g = Graphics::FromImage(surface);
		g->Clear(Color::White); // Temiz zemin

		// Eksenleri Çiz
		Pen^ penAxis = gcnew Pen(Color::Black, 2.0f);
		g->DrawLine(penAxis, halfW, 0, halfW, height);
		g->DrawLine(penAxis, 0, halfH, width, halfH);

		// Mavi Çizgi Kalemi
		Pen^ penLine = gcnew Pen(Color::Blue, 3.0f);

		float prev_x_screen = 0;
		float prev_y_screen = 0;
		bool firstPoint = true;

		// Ekranın en solundan en sağına kadar tara
		for (int col = 0; col < width; col += 2) {
			float x_screen = (float)(col - halfW);

			// Normalize et (Sadece X'i kullanıyoruz)
			// mean[0] -> X verilerinin ortalaması
			// std[0]  -> X verilerinin standart sapması
			float x_norm = (x_screen - mean[0]) / std[0];

			// Ağa sor (Giriş 1 boyutlu olduğu için tek elemanlı dizi)
			float inputArr[1] = { x_norm }; //o anki x degerini normalize et
			float* output = forwardPass(multiLayerNet, inputArr);	//aga sor:x bu ise y kac olmali sence

			// Çıktıyı al (Normalize edilmiş Y)
			float y_norm = output[0];

			// Denormalize et (Gerçek Y değerine çevir)
			// mean[1] -> Y verilerinin ortalaması
			// std[1]  -> Y verilerinin standart sapması
			float y_real = (y_norm * std[1]) + mean[1];

			// Ekran koordinatına çevir
			float y_screen_final = halfH - y_real;

			// Çizgiyi Çek
			if (!firstPoint) {
				// Taşmaları önlemek için sınır kontrolü
				if (y_screen_final > -500 && y_screen_final < height + 500) {
					g->DrawLine(penLine, prev_x_screen, prev_y_screen, (float)col, y_screen_final);
				}
			}

			prev_x_screen = (float)col;
			prev_y_screen = y_screen_final;
			firstPoint = false;
		}
		delete penAxis; delete penLine; delete g;
	}

	else
	{
		// 2. Piksel Piksel Tarama ve Boyama
		for (int row = 0; row < height; row++) {
			for (int col = 0; col < width; col++) {
				// Koordinat dönüşümü (Ekran -> Veri)
				x[0] = (float)(col - halfW);
				x[1] = (float)(halfH - row);

				// Normalize et
				x[0] = (x[0] - mean[0]) / std[0];
				x[1] = (x[1] - mean[1]) / std[1];

				// Tahmin Yap
				int predictedClass = test_multilayer(x, multiLayerNet);

				// RENKLERİ EŞLEŞTİR (Senin nokta renklerine uyumlu hale getirdim)
				Color c;
				switch (predictedClass) {
				case 0: c = Color::FromArgb(80, 80, 80); break;     // SİYAH noktalar için KOYU GRİ zemin
				case 1: c = Color::FromArgb(255, 180, 180); break; // KIRMIZI noktalar için PEMBE zemin
				case 2: c = Color::FromArgb(180, 180, 255); break; // MAVİ noktalar için AÇIK MAVİ zemin
				case 3: c = Color::FromArgb(180, 255, 180); break; // YEŞİL noktalar için AÇIK YEŞİL zemin
				case 4: c = Color::FromArgb(255, 255, 180); break; // SARI noktalar için AÇIK SARI
				default: c = Color::White;
				}

				surface->SetPixel(col, row, c);
			}
		}
	}

	// 3. Noktaları Tekrar Üzerine Çiz (Gömülüp kaybolmasınlar)
	drawSamplesOnBitmap(surface);

	// 4. Ekrana Bas
	pictureBox1->Image = surface;

	// Temizlik
	delete[] x;
	delete[] mean;
	delete[] std;
}

	   // Yardımcı fonksiyon: Noktaları bitmap'e çiz
	   void drawSamplesOnBitmap(Bitmap^ surface) {
		   Graphics^ g = Graphics::FromImage(surface);

		   for (int i = 0; i < numSample; i++) {
			   Pen^ pen;
			   switch (int(targets[i])) {
			   case 0: pen = gcnew Pen(Color::Black, 3.0f); break;
			   case 1: pen = gcnew Pen(Color::Red, 3.0f); break;
			   case 2: pen = gcnew Pen(Color::Blue, 3.0f); break;
			   case 3: pen = gcnew Pen(Color::Green, 3.0f); break;
			   case 4: pen = gcnew Pen(Color::Yellow, 3.0f); break;
			   case 5: pen = gcnew Pen(Color::Orange, 3.0f); break;
			   default: pen = gcnew Pen(Color::YellowGreen, 3.0f);
			   }

			   int temp_x = int(Samples[i * inputDim]) + pictureBox1->Width / 2;
			   int temp_y = pictureBox1->Height / 2 - int(Samples[i * inputDim + 1]);

			   g->DrawLine(pen, temp_x - 5, temp_y, temp_x + 5, temp_y);
			   g->DrawLine(pen, temp_x, temp_y - 5, temp_x, temp_y + 5);

			   delete pen;
		   }

		   delete g;
	   }

private: System::Void checkBox1_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
	// Momentum checkbox değiştiğinde
	if (useMomentumCheckBox->Checked) {
		momentumBox->Enabled = true;
		momentumBox->Text = "0.9";
	}
	else {
		momentumBox->Enabled = false;
		momentumBox->Text = "0.0";
	}
}

	   // Diğer event handler'lar
private: System::Void label5_Click(System::Object^ sender, System::EventArgs^ e) {}
private: System::Void label7_Click(System::Object^ sender, System::EventArgs^ e) {}
private: System::Void textBox2_TextChanged(System::Object^ sender, System::EventArgs^ e) {}
private: System::Void textBox5_TextChanged(System::Object^ sender, System::EventArgs^ e) {}
private: System::Void groupBox3_Enter(System::Object^ sender, System::EventArgs^ e) {}

private: System::Void checkBox1_CheckedChanged_1(System::Object^ sender, System::EventArgs^ e) {
}
};
}