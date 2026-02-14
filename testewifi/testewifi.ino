#include <WiFiManager.h> // Inclui a biblioteca mágica

void setup() {
    Serial.begin(115200);

    // Criamos o objeto wifiManager
    WiFiManager wm;

    // Se quiser resetar as configurações salvas para testar, 
    // descomente a linha abaixo (depois comente de novo)
    // wm.resetSettings();

    // Isso cria o portal de configuração
    // Se ele não conectar no Wi-Fi salvo, vira um AP chamado "Configura-ESP32"
    bool res;
    res = wm.autoConnect("Configura-ESP32"); 

    if(!res) {
        Serial.println("Falha na conexão. Reiniciando...");
        ESP.restart();
    } 
    else {
        // Se chegou aqui, está conectado!
        Serial.println("Conectado com sucesso!");
        Serial.print("Endereço IP: ");
        Serial.println(WiFi.localIP());
    }
}

void loop() {
    // Seu código principal aqui
}
