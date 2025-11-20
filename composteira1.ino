#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Firebase_ESP_Client.h>
#include <addons/TokenHelper.h>
#include <NTPClient.h>
#include <WiFiUdp.h>


//=========================================
/* 2. Define a Chave da API (API Key) */
#define API_KEY "####################"

/* 3. Define o ID do projeto (Project ID) */
#define FIREBASE_PROJECT_ID "########"

/* 4. Define o Email e senha do usuário já registrado ou adicionado ao seu projeto */
#define USER_EMAIL "#########"
#define USER_PASSWORD "########"

WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "a.st1.ntp.br", -3 * 3600);

struct tm data;
int hora;
char data_formatada[64];
int ATUALIZAR_DH;
String hora_ntp;
String data_hora;


FirebaseData fbdo;

FirebaseAuth auth;
FirebaseConfig config;


void fcsUploadCallback(CFS_UploadStatusInfo info) {
    if (info.status == firebase_cfs_upload_status_init)
    {
        Serial.printf("\nUploading data (%d)...\n", info.size);
    }
    else if (info.status == firebase_cfs_upload_status_upload)
    {
        Serial.printf("Uploaded %d%s\n", (int)info.progress, "%");
    }
    else if (info.status == firebase_cfs_upload_status_complete)
    {
        Serial.println("Upload completed ");
    }
    else if (info.status == firebase_cfs_upload_status_process_response)
    {
        Serial.print("Processing the response... ");
    }
    else if (info.status == firebase_cfs_upload_status_error)
    {
        Serial.printf("Upload failed, %s\n", info.errorMsg.c_str());
    }
}

//------------------------------------------------------
int sensor_pin = A0;
int D3;
int output_value ;
int readD1;
int readD2;
int readD3;
int readD4;
int Pin_D1 = 4;
int Pin_D2 = 5;
int Pin_D3 = 14;
int Pin_D4 = 12;
//------------------------------------------------------

//DS18B20
#define ONE_WIRE_BUS D3 // Pino ao qual o sensor de temperatura está conectado
#define ONE_WIRE_MAX_DEV 4 // O número máximo de dispositivos

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature DS18B20(&oneWire);
int numberOfDevices;
DeviceAddress devAddr[ONE_WIRE_MAX_DEV]; 
float tempDev[ONE_WIRE_MAX_DEV];
float tempDevLast[ONE_WIRE_MAX_DEV]; 
long lastTemp;
const int durationTemp = 1000;
//------------------------------------------

//WIFI
const char* ssid = "######";
const char* password = "######";

//------------------------------------------


String GetAddressToString(DeviceAddress deviceAddress){
  String str = "";
  for (uint8_t i = 0; i < 8; i++){
    if( deviceAddress[i] < 16 ) str += String(0, HEX);
    str += String(deviceAddress[i], HEX);
  }
  return str;
}

float SetupDS18B20(int i){
  DS18B20.begin();
  DS18B20.requestTemperatures();
  DS18B20.getAddress(devAddr[i], i);
  DS18B20.getResolution( devAddr[i] );
  float tempC = DS18B20.getTempC( devAddr[i] );
  Serial.print("getAdrress: ");
  Serial.println( GetAddressToString( devAddr[i] ));
  Serial.print("Temperature: ");
  Serial.println(tempC);
  return tempC;
}

String SetupDS18B20_Serial(int i){
  DS18B20.begin();
  DS18B20.requestTemperatures();
  DS18B20.getAddress(devAddr[i], i);
  DS18B20.getResolution( devAddr[i] );
  return GetAddressToString( devAddr[i] );
}

void setup() {

  Serial.begin(115200);

  pinMode(Pin_D1, OUTPUT);
  pinMode(Pin_D2, OUTPUT);
  pinMode(Pin_D3, OUTPUT);
  pinMode(Pin_D4, OUTPUT);

  Serial.println("");
  Serial.println("Iniciando conexão Wifi");
  WiFi.begin(ssid, password);
  Serial.println("");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  timeClient.begin();

  Serial.printf("Firebase Client v%s\n\n", FIREBASE_CLIENT_VERSION);
  config.api_key = API_KEY;
  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;
  config.token_status_callback = tokenStatusCallback;
  Firebase.reconnectNetwork(true);
  fbdo.setBSSLBufferSize(4096, 1024);
  fbdo.setResponseSize(2048);
  Firebase.begin(&config, &auth);


}


// Leitura do sensor analógico 1 (Multiplexado)
int analogRead1() {
    digitalWrite(Pin_D1, HIGH); // Liga D1
    digitalWrite(Pin_D2, LOW); // Desliga D2
    digitalWrite(Pin_D3, LOW); // Desliga D3
    digitalWrite(Pin_D4, LOW); // Desliga D4
    return analogRead(0);
}

// Leitura do sensor analógico 2 (Multiplexado)
int analogRead2() {
    digitalWrite(Pin_D1, LOW); // Desliga D1
    digitalWrite(Pin_D2, HIGH); // Liga D2
    digitalWrite(Pin_D3, LOW); // Desliga D3
    digitalWrite(Pin_D4, LOW); // Desliga D4
    return analogRead(0);
}

// Leitura do sensor analógico 3 (Multiplexado)
int analogRead3() {
    digitalWrite(Pin_D1, LOW); // Desliga D1
    digitalWrite(Pin_D2, LOW); // Desliga D2
    digitalWrite(Pin_D3, HIGH); // Liga D3
    digitalWrite(Pin_D4, LOW); // Desliga D4
    return analogRead(0);
}

// Leitura do sensor analógico 4 (Multiplexado)
int analogRead4() {
    digitalWrite(Pin_D1, LOW); // Desliga D1
    digitalWrite(Pin_D2, LOW); // Desliga D2
    digitalWrite(Pin_D3, LOW); // Desliga D3
    digitalWrite(Pin_D4, HIGH); // Liga D4
    return analogRead(0);
}


// Função para ler a umidade dos 4 sensores
void humid() {
  // Leitura do sensor 1
  readD1 = analogRead1();
  Serial.print("Umidade 1 (Bruto): ");
  Serial.println(readD1);
  // Mapeia o valor lido para porcentagem (ajuste os valores 1000 e 100 conforme calibração)
  readD1 = map(readD1,1000,100,0,100);
  delay(1000);

  // Leitura do sensor 2
  readD2 = analogRead2();
  Serial.print("Umidade 2 (Bruto): ");
  Serial.println(readD2);
  readD2 = map(readD2,1000,100,0,100);
  delay(1000);

  // Leitura do sensor 3
  readD3 = analogRead3(); 
  Serial.print("Umidade 3 (Bruto): ");
  Serial.println(readD3);
  readD3 = map(readD3,1000,100,0,100);
  delay(1000);

  // Leitura do sensor 4
  readD4 = analogRead4(); 
  Serial.print("Umidade 4 (Bruto): ");
  Serial.println(readD4);
  readD4 = map(readD4,1000,100,0,100);
  delay(1000);

  // Exibe os valores em porcentagem
  Serial.print("Umidade 1 : "); 
  Serial.print(readD1);
  Serial.println("%");

  Serial.print("Umidade 2 : "); 
  Serial.print(readD2);
  Serial.println("%");

  Serial.print("Umidade 3 : "); 
  Serial.print(readD3);
  Serial.println("%");

  Serial.print("Umidade 4 : "); 
  Serial.print(readD4);
  Serial.println("%");
}

void loop() {
  
  // Atualiza o horário via NTP
  timeClient.update();
  hora = timeClient.getEpochTime();
  
  // Configura a estrutura de tempo
  timeval tv;
  tv.tv_sec = hora;
  settimeofday(&tv, NULL);
  time_t tt = time(NULL);
  data = *gmtime(&tt);
  
  // Formata a data
  strftime(data_formatada, 64, "%d/%m/%Y", &data);
  String dteste = data_formatada;
  data_hora = dteste + " " + timeClient.getFormattedTime();
  // Serial.println(data_hora);
  
  // Verifica se o Firebase está pronto
  if(Firebase.ready()) {
    
    FirebaseJson content;
    String documentPath = "monitoramento1"; // Caminho do documento no Firestore

    // Lê e adiciona as temperaturas ao JSON
    content.set("fields/"+SetupDS18B20_Serial(0)+"/doubleValue",SetupDS18B20(0));
    content.set("fields/"+SetupDS18B20_Serial(1)+"/doubleValue",SetupDS18B20(1));
    content.set("fields/"+SetupDS18B20_Serial(2)+"/doubleValue",SetupDS18B20(2));
    content.set("fields/"+SetupDS18B20_Serial(3)+"/doubleValue",SetupDS18B20(3));

    // Lê as umidades
    humid();
    delay(1000);
    
    // Adiciona as umidades ao JSON
    content.set("fields/umidade1/doubleValue", readD1);
    content.set("fields/umidade2/doubleValue", readD2);
    content.set("fields/umidade3/doubleValue", readD3);
    content.set("fields/umidade4/doubleValue", readD4);
    delay(1000);

    // Adiciona data e hora e timestamp
    content.set("fields/data_hora/stringValue", data_hora);
    content.set("fields/timestamp/doubleValue", hora);
    Serial.println(data_hora);

    Serial.println(Firebase.getCurrentTime());
    
    Serial.println("Criando documento... ");
    Serial.println(content.raw());

    Serial.println(documentPath.c_str());

    // Envia os dados para o Firestore
    if (Firebase.Firestore.createDocument(&fbdo, FIREBASE_PROJECT_ID, "", documentPath.c_str(), content.raw()))
      Serial.printf("ok\n%s\n\n", fbdo.payload().c_str());
    else
      Serial.println(fbdo.errorReason());
  }
  
  // Aguarda 1 hora antes da próxima leitura (3600000 ms)
  delay(3600000);

}
