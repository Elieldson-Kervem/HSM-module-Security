#include <EEPROM.h>


const int pinoTampa = 2;
const int pinoMivemneto = 3;
const ledVerde = 8;
const ledVerde = 8;
const ledVermelho = 9;
//variaveis de monitoramento de portas

char chaveSecrete[17] = "HSMN"; //chave secreta
char violado = false; //começa em falso


void setup(){
    Serial.begin(9600);
    pinMode(pinoTampa, IPUT_PULLUP); //começa com a tampa fechada
    pinMode(pinoMivemneto, INPUT);
    pinMode(ledVerde, OUTPUT);
    pinMode(ledVermelho, OUTPUT)

    for( int i = 0; i < 16; i++){
    EEPROM.write(i, chaveSecrete[i])
    //chave secreta 
};


  Serial.println("=== HSM INICIALIZADO ===");
  Serial.print("Chave ativa na memoria: ");
  Serial.println(chaveSecrete);
};

//loop pra ficar verificando a condição violado
void loop(){
    while (!violado)
    {
       int estadTampa = digitalRead(pinoTampa);
       int estadoMoviemnto = digitalRead(pinoMivemneto)
    }

    if(estadTampa == HIGH || estadoMoviemnto == HIGH){
         zeroizarSistema();
    }else {
      digitalWrite(ledVerde, HIGH);
      digitalWrite(ledVermelho, LOW);
    }
    
};


void zeroizarSistema(){
    violado = true;
    digitalWrite(ledVerde, LOW);
    digitalWrite(ledVermelho, HIGH);

    menset(chaveSecrete, 0, sizeof(chaveSecrete))

    for(int i =0; i < 16; i++){
        EEPROM.write(i, 0x00)
    }

        Serial.println("\n[ALERTA CRITICO] VIOLACAO FISICA DETECTADA!");
        Serial.println("Executando zeroizacao criptografica...");
        Serial.print("Conteudo atual da memoria: ");

        for(int i =0; i < 16; i++){
            Serial.print(EEPROM.read(i));
        }

        Serial.println("\nSistema bloqueado. Chaves destruidas.");
}
