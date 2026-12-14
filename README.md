# 🌱 Smart Agriculture AI System

**AI-Enabled IoT and Sensor-Based Precision Agriculture System**

An intelligent agriculture solution integrating Internet of Things (IoT), Machine Learning, and cloud technology to support data-driven farming decisions.

## 📌 Overview

Smart Agriculture AI is an AI-powered precision agriculture project developed to help farmers make informed decisions using real-time environmental and soil data.

The system integrates ESP32-based sensors, ThingSpeak cloud monitoring, Machine Learning models, and an Android application.

It consists of three major AI modules:

- Crop Recommendation
- Fertilizer Recommendation
- Smart Irrigation Prediction

The objective is to improve agricultural productivity, optimize resource utilization, and support smarter farming practices.

## ✨ Key Features

### 1. 🌾 Crop Recommendation

Predicts the most suitable crop based on soil and environmental conditions.

**Input parameters:**
- Soil pH
- Soil Moisture
- Temperature
- Humidity
- Rainfall

### 2. 🧪 Fertilizer Recommendation

Recommends suitable fertilizers based on soil characteristics and crop requirements.

**Input parameters:**
- Soil Type
- Soil pH
- Soil Moisture
- Organic Carbon
- Electrical Conductivity
- Nitrogen
- Phosphorus
- Potassium
- Crop Type

### 3. 💧 Smart Irrigation Prediction

Predicts whether irrigation is required using environmental and soil conditions.

**Input parameters:**
- Soil Moisture
- Temperature
- Humidity
- Rainfall

The system also supports automated irrigation control through ESP32, a relay module, and a water pump.

## 🔌 IoT and Hardware Integration

The hardware system uses an ESP32 microcontroller for real-time sensor monitoring.

**Main components:**
- ESP32 Development Board
- DHT22 Temperature and Humidity Sensor
- Capacitive Soil Moisture Sensor
- Soil pH Sensor
- Rain Sensor
- DS3231 RTC Module
- Relay Module
- Water Pump
- Buzzer

### ThingSpeak Cloud Integration

Sensor readings are transmitted to ThingSpeak for:
- Real-time environmental monitoring
- Sensor data visualization
- Historical data analysis
- Cloud-based data collection

## 📱 Android Application

The SmartAgricultureAI Android application provides an interface for monitoring agricultural parameters and displaying relevant information.

**Technologies:**
- Java
- Android Studio
- MPAndroidChart
- ThingSpeak API

## 🤖 Machine Learning Models

### Crop Recommendation
- Decision Tree
- Random Forest
- Logistic Regression
- K-Nearest Neighbors (KNN)
- Support Vector Machine (SVM)
- XGBoost

### Fertilizer Recommendation
- Decision Tree
- Random Forest
- Support Vector Machine (SVM)
- K-Nearest Neighbors (KNN)
- Naive Bayes
- XGBoost

### Irrigation Prediction
- Random Forest
- K-Nearest Neighbors (KNN)
- Support Vector Machine (SVM)
- Logistic Regression

Models are evaluated using appropriate classification metrics, including accuracy, precision, recall, and F1-score.

## 🛠️ Technologies Used

| Category | Technologies |
|---|---|
| Programming | Python, Java, C++ |
| Machine Learning | Scikit-learn, XGBoost |
| Data Processing | Pandas, NumPy |
| Visualization | Matplotlib, MPAndroidChart |
| IoT | ESP32, Arduino IDE |
| Cloud | ThingSpeak |
| Android Development | Android Studio |
| Model Storage | Joblib |
| Development Environment | Google Colab |

## 📂 Project Structure

```text
Smart-Agriculture-AI/
│
├── Hardware/
│   ├── ESP32_Code/
│   ├── Circuit_Diagram/
│   └── Hardware_Images/
│
├── AI_Models/
│   ├── Crop_Recommendation/
│   ├── Fertilizer_Recommendation/
│   └── Irrigation_Prediction/
│
├── Android_App/
│   └── SmartAgricultureAI/
│
├── Dataset/
│
├── Documentation/
│   ├── Project_Report.pdf
│   └── Project_Images/
│
├── Research_Paper/
│
├── README.md
└── requirements.txt
```

## 🚀 Installation and Setup

### 1. Clone the Repository

```bash
git clone https://github.com/YOUR_USERNAME/Smart-Agriculture-AI.git
```

### 2. Navigate to the Project

```bash
cd Smart-Agriculture-AI
```

### 3. Install Python Dependencies

```bash
pip install -r requirements.txt
```

### 4. Run the Machine Learning Modules

Open the respective notebooks or Python scripts in Google Colab or a Python environment.

### 5. Hardware Setup

Upload the ESP32 firmware using Arduino IDE and configure the Wi-Fi and ThingSpeak credentials locally.

## 🔬 Project Objectives

- Develop intelligent crop recommendation using Machine Learning.
- Recommend suitable fertilizers based on soil properties.
- Predict irrigation requirements using sensor and environmental data.
- Monitor real-time agricultural conditions using IoT.
- Integrate cloud-based monitoring and Android application support.
- Promote efficient water and agricultural resource utilization.

## 👩‍💻 Author

**Bhumika Vadhvani**

B.Tech – Artificial Intelligence and Data Science

Sankalchand Patel University, India

## 🎓 Project Category

- Artificial Intelligence
- Internet of Things (IoT)
- Machine Learning
- Precision Agriculture
- Smart Farming

## 📌 Future Enhancements

- Machine Learning-based crop yield prediction.
- Advanced weather-based agricultural advisory.
- Improved real-time AI recommendations.
- Additional agricultural automation features.

---

**🌱 Smart Agriculture AI — Integrating Artificial Intelligence and IoT for Smarter Farming.**
