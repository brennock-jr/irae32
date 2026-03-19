#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>//Para o servidor web assíncrono que vamos usar
#include <Arduino.h>
#include <WiFi.h> //Pra usar o wifi
#include <LittleFS.h> //Isso é pra acessar o arquivo de texto com a senha do wifi
//Falando nisso, essa implementação de LittleFS está meio capenga, ela não faz tudo o que o Spiffs faz


String readConfigKey(const String& conteudo,const String& chave );//Lê a configuração do wifi contido no /data/config.txt

String user_login = "";
String user_pass = "";
String token_autenticacao = "";

//Abrindo o server na porta 80
AsyncWebServer server(80);

String header; //Essa variável guarda a requisição HTTP

void setupRoutes(){
  //Rotas pra onde o servidor irá responder
  server.on("/",HTTP_GET,([]AsyncWebServerRequest* req){
    //Responde quando usuário acessar o ip do dispositivo
    req->send(LittleFS,"login.html","text/html");
  });

  server.on("/login",HTTP_POST,[]AsyncWebServerRequest* req{
    //Quando o usuário digitar a senha
    if(!req->hasParam("usuario",true) || !req->hasParam("senha",true)){
      req->send(400,"text/play","Usuário ou Senha ausentes!");
      return;
    }
    String usuario = req->getParam("usuario",true)->value();
    String senha = req->getParam("senha",true)->value();
    if(usuario == user_login && senha == user_pass){
      req->send(200,"text/plain",token_autenticacao);
    }else{
      req->send(401,"text/plain","Credenciais inválidas!");
    }
  });
  server.on("/dashboard",HTTP_GET,[](AsyncWebServerRequest* req){
    req->send
  });
}


void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  //Token de login
  token_autenticacao = String(random(100000,999999));
  delay(500);
  //////////////////Testes iniciais//////////////////////
  if (!LittleFS.begin(true)) {
    Serial.println("FALHA! ao iniciar LittleFS!\n");
    return;
  }
  Serial.println("LittleFS Montado com sucesso!");
  if(!LittleFS.exists("/config.txt")){
    Serial.println("Dados de wifi ausentes!\nNão é possível conectar à rede");
    return;
  }
  File file = LittleFS.open("/config.txt");
  if(!file){
    Serial.println("Problemas ao abrir arquivo de wifi!");
  }
  /////////////////////////////////////////

  String conteudo = file.readString();
  file.close();
  //Pega o ssid e a senha do arquivo config.txt para conectar ao WIFI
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
  //Obtendo o usuário autorizado de config.txt
  user_login = readConfigKey(conteudo,"user_login");
  user_pass = readConfigKey(conteudo,"user_pass");

  setupRoutes();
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

