#include <EEPROM.h>

const int pinoTampa = 2;
const int pinoMovimento = 3;
const int ledVerde = 8;
const int ledVermelho = 9;

char chaveSecreta[17] = "HSMN";
bool violado = false;
int estadoInicialMovimento;

void setup() {
  Serial.begin(9600);
  pinMode(pinoTampa, INPUT_PULLUP);
  pinMode(pinoMovimento, INPUT_PULLUP);
  pinMode(ledVerde, OUTPUT);
  pinMode(ledVermelho, OUTPUT);

  for (int i = 0; i < 16; i++) {
    EEPROM.write(i, chaveSecreta[i]);
  }

  delay(100);
  estadoInicialMovimento = digitalRead(pinoMovimento);

  Serial.println("=== HSM INICIALIZADO ===");
  Serial.print("Chave ativa na memoria: ");
  Serial.println(chaveSecreta);
  Serial.print("Leitura inicial -> Tampa (Pino 2): ");
  Serial.print(digitalRead(pinoTampa));
  Serial.print(" | Movimento (Pino 3): ");
  Serial.println(estadoInicialMovimento);
}

void loop() {
  if (!violado) {
    int estadoTampa = digitalRead(pinoTampa);
    int estadoMovimento = digitalRead(pinoMovimento);

    if (estadoTampa == HIGH || estadoMovimento != estadoInicialMovimento) {
      zeroizarSistema(estadoTampa == HIGH ? "TAMPA ABERTA" : "MOVIMENTO DETECTADO");
    } else {
      digitalWrite(ledVerde, HIGH);
      digitalWrite(ledVermelho, LOW);
    }
  }
}

void zeroizarSistema(const char* motivo) {
  violado = true;
  digitalWrite(ledVerde, LOW);
  digitalWrite(ledVermelho, HIGH);

  memset(chaveSecreta, 0, sizeof(chaveSecreta));

  for (int i = 0; i < 16; i++) {
    EEPROM.write(i, 0x00);
  }

  Serial.print("\n[ALERTA CRITICO] VIOLACAO FISICA DETECTADA: ");
  Serial.println(motivo);
  Serial.println("Executando zeroizacao criptografica...");
  Serial.print("Conteudo atual da memoria: ");

  for (int i = 0; i < 16; i++) {
    Serial.print(EEPROM.read(i));
  }

  Serial.println("\nSistema bloqueado. Chaves destruidas.");
}