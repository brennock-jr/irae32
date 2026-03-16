#include <WiFi.h> //Pra usar o wifi
#include <SPIFFS.h> //Isso é pra acessar o arquivo de texto com a senha do wifi
String ssid;
String password;
void readWifiConfig(){
  File file = SPIFFS.open("/wifi.txt","r");
  if(!file){
    Serial.println("Erro ao acessar a senha do wifi!");
    return;
  }
  ssid = file.readStringUntil('\n');
  Serial.println(ssid);
  password = file.readStringUntil('\n');
  Serial.println(password);
  ssid.trim();
  password.trim();
  file.close();
}

void setup() {
  Serial.begin(115200);

  if (SPIFFS.begin()) {
Serial.println("Sucesso ao inicializar o SPIFFS");
  } else {
Serial.println("Erro ao inicializar o SPIFFS ");
  }

  readWifiConfig();
  WiFi.begin(ssid,password);

  

  Serial.println(WiFi.localIP());
}



void loop() {

}