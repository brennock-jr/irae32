#include <Arduino.h>
#include <WiFi.h> //Pra usar o wifi
#include <LittleFS.h> //Isso é pra acessar o arquivo de texto com a senha do wifi
//Falando nisso, essa implementação de LittleFS está meio capenga, ela não faz tudo o que o Spiffs faz

String readConfigKey(const String& conteudo,const String& chave );//Lê a configuração do wifi contido no /data/wifi.txt
void startEmergencyMode();

//Abrindo o server na porta 80
WiFiServer server(80);

String header; //Essa variável guarda a requisição HTTP

//Sincronização através do relógio integrado
unsigned long tempoAtual = millis();
unsigned long tempoPrevio = 0;
const long timeOut = 2000;//Em milisegundos

void setup() {
  Serial.begin(115200);
  delay(500);
  if (!LittleFS.begin(true)) {
    Serial.println("FALHA! ao iniciar LittleFS!\n");
    return;
  }
  Serial.println("LittleFS Montado com sucesso!");
  if(!LittleFS.exists("/wifi.txt")){
    Serial.println("Dados de wifi ausentes!\nNão é possível conectar à rede");
    return;
  }
  File file = LittleFS.open("/wifi.txt");
  if(!file){
    Serial.println("Problemas ao abrir arquivo de wifi!");
  }
  String conteudo = file.readString();
  file.close();
  //Pega o ssid e a senha do arquivo wifi.txt
  String ssid = readConfigKey(conteudo,"wifi_ssid");
  String pass = readConfigKey(conteudo,"wifi_pass");
  WiFi.begin(ssid,pass);
  Serial.println("Conectando ao wifi");
  //Testamos se conseguimos nos conectar à rede
  for(int tentativas=1;tentativas<10 || WiFi.status() != WL_CONNECTED;tentativas++){
    Serial.print(".");
    delay(500);
    if(tentativas>=10){
      Serial.print("\nNão Foi possível conectar à Rede :/");
    }
  }

  Serial.print("Conectado à: "+ ssid);
  Serial.println(WiFi.localIP());
  server.begin();
}

void loop() {
  WiFiClient cliente = server.available();//Espera um cliente conectar nessa iteração do loop
  if(!cliente){ //Nenhum cliente conectou, o programa libera para a próxima vez
    return;
  }
  String requisicao = "";
  unsigned long inicio = millis();
  if(client.connected)
}

String readConfigKey(const String& conteudo, const String& chave){
  String busca = chave + "=";
  String resposta;
  int inicio = conteudo.indexOf(busca);
  if(inicio == -1) return ""; //Agente não encontrou a string no conteudo do arquivo.
  inicio += busca.length();//Pulamos o tamanho da chave
  int fim = conteudo.indexOf("\n",inicio);//Encontramos onde está o final da linha
  resposta = conteudo.substring(inicio,fim);
  resposta.trim();
  return resposta;
}

