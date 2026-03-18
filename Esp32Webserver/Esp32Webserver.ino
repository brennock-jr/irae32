#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>//Para o servidor web assíncrono que vamos usar
#include <Arduino.h>
#include <WiFi.h> //Pra usar o wifi
#include <LittleFS.h> //Isso é pra acessar o arquivo de texto com a senha do wifi
//Falando nisso, essa implementação de LittleFS está meio capenga, ela não faz tudo o que o Spiffs faz


String readConfigKey(const String& conteudo,const String& chave );//Lê a configuração do wifi contido no /data/wifi.txt


//Abrindo o server na porta 80
AsyncWebServer server(80);
AsyncWebSocket ws ("/ws"); //Estabelecendo o websocket em ws://[ip-do-esp]/ws
AsyncEventSource events("/events"); //Source dos eventos mandados pelo servidor
//Funções para tratar as requisições http
void onRequest(AsyncWebServerRequest *request){
  //Requisição não especificada
  request->send(404);
}
void onUpload(AsyncWebServerRequest *request, String filename, size_t index, uint8_t *data, size_t len, bool final){
  //Handle upload
}
void onBody(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total){

}
void onEvent(AsyncWebSocket * server, AsyncWebSocketClient * client, AwsEventType type, void * arg, uint8_t *data, size_t len){
  
}


String header; //Essa variável guarda a requisição HTTP


void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  String token_autenticacao="";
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
  //Conectando o ESPAsyncWebServer
    //Adicionando o websocket
  ws.onEvent(onEvent);
  server.addHandler(&ws);
    //AsyncEventSource
  server.addHandler(&events);
    //Respondendo a requisições
  server.on("/",HTTP_GET, [](AsyncWebServerRequest* req){
    req->send(LittleFS,"login.html","text/html")
  });
  server.on("/login",HTTP_GET,[](AsyncWebServerRequest* req){
    
  });
  //Gerando token random para autenticar o usuário
  token_autenticacao = String(random(100000,999999))
  server.begin();
}

void loop() {
 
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

