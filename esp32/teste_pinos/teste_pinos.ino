/*
 * InnovaRoom — TESTE DE PINOS do ESP32 (placa de 30 pinos)
 *
 * Serve para descobrir o que está ligado em cada pino da placa.
 * Grave este código, abra o Monitor Serial em 115200 (com "Nova linha")
 * e digite um comando:
 *
 *   l      = LER todos os pinos uma vez e dizer o que parece ligado em cada um
 *   m      = MONITORAR: mostra na hora qual pino mudou (aperte um micro switch
 *            e veja qual pino aparece). Digite qualquer coisa para parar.
 *   a      = ACENDER/ACIONAR as saídas uma por uma: cada pino fica 1,5 s em HIGH
 *            e depois 1,5 s em LOW. Veja qual relé clica ou qual LED acende,
 *            e em qual das duas fases (HIGH ou LOW).
 *   t33    = testar só um pino (ex.: t33 = D33 em HIGH e depois em LOW)
 *   ?      = mostrar os comandos de novo
 *
 * SEGURANÇA: o teste de saída NÃO liga os pinos dos micro switches (32, 18, 27),
 * nem pinos que estejam ligados no GND, nem os do DY50 (16 e 17), nem os de
 * "só entrada".
 * Ligar o relé destrava a solenoide por 1,5 s — é normal.
 *
 * Depois do teste, grave de novo o solenoid_arduino.ino.
 */

struct Pino {
  int gpio;
  const char *nome;      // nome escrito na placa
  const char *noCodigo;  // para que o InnovaRoom usa esse pino
  bool soEntrada;        // 34, 35, 36 e 39 não têm saída nem pull interno
};

const Pino PINOS[] = {
  {33, "D33", "rele da solenoide 1",        false},
  {26, "D26", "rele da solenoide 2",        false},
  {13, "D13", "rele da solenoide 3",        false},
  {32, "D32", "micro switch da solenoide 1", false},
  {18, "D18", "micro switch da solenoide 2", false},
  {27, "D27", "micro switch da solenoide 3", false},
  {22, "D22", "LED 1 vermelho",             false},
  {23, "D23", "LED 1 verde",                false},
  {19, "D19", "LED 2 vermelho",             false},
  {21, "D21", "LED 2 verde",                false},
  {14, "D14", "LED 3 vermelho",             false},
  {5,  "D5",  "LED 3 verde",                false},
  {16, "RX2", "DY50 (TX do leitor)",        false},
  {17, "TX2", "DY50 (RX do leitor)",        false},
  {25, "D25", "livre (deu defeito no switch 2)", false},
  {4,  "D4",  "livre",                      false},
  {15, "D15", "livre",                      false},
  {2,  "D2",  "livre (LED azul da placa)",  false},
  {12, "D12", "nao usar (atrapalha ligar)", false},
  {34, "D34", "livre (so entrada)",         true},
  {35, "D35", "livre (so entrada)",         true},
  {36, "VP",  "livre (so entrada)",         true},
  {39, "VN",  "livre (so entrada)",         true},
};
const int NUM_PINOS = sizeof(PINOS) / sizeof(PINOS[0]);
const unsigned long TEMPO_SAIDA_MS = 1500;

bool ehDY50(int gpio) { return gpio == 16 || gpio == 17; }
// Pinos dos micro switches no InnovaRoom: nunca viram saída (o switch liga o pino no GND).
bool ehSwitch(int gpio) { return gpio == 32 || gpio == 18 || gpio == 27; }
// Pinos dos LEDs: um LED com resistor até o GND "parece" GND na leitura, mas é seguro ligar.
bool ehLed(int gpio) { return gpio == 23 || gpio == 22 || gpio == 21 || gpio == 19 || gpio == 18 || gpio == 4; }

const Pino *acharPino(int gpio) {
  for (int i = 0; i < NUM_PINOS; i++) if (PINOS[i].gpio == gpio) return &PINOS[i];
  return nullptr;
}

// Lê o pino com pull-up e com pull-down para adivinhar o que está ligado.
// 0 = solto, 1 = ligado no GND, 2 = puxado para cima (3V3/5V, IN do relé...), 3 = instável
int diagnosticar(const Pino &p, int &valorSemPull) {
  if (p.soEntrada) {
    pinMode(p.gpio, INPUT);
    delay(2);
    valorSemPull = digitalRead(p.gpio);
    return -1;
  }
  pinMode(p.gpio, INPUT_PULLUP);
  delay(3);
  int comPullUp = digitalRead(p.gpio);
  pinMode(p.gpio, INPUT_PULLDOWN);
  delay(3);
  int comPullDown = digitalRead(p.gpio);
  pinMode(p.gpio, INPUT);
  valorSemPull = comPullUp;
  if (comPullUp == HIGH && comPullDown == LOW) return 0;
  if (comPullUp == LOW && comPullDown == LOW) return 1;
  if (comPullUp == HIGH && comPullDown == HIGH) return 2;
  return 3;
}

void ajuda() {
  Serial.println();
  Serial.println("=== InnovaRoom - TESTE DE PINOS ===");
  Serial.println("l   = ler todos os pinos");
  Serial.println("m   = monitorar mudancas (aperte os switches); qualquer tecla para parar");
  Serial.println("a   = acionar as saidas uma por uma (veja rele/LED)");
  Serial.println("t33 = testar so o pino 33 (HIGH e depois LOW; troque pelo numero)");
  Serial.println("?   = ajuda");
}

void lerTodos() {
  Serial.println();
  Serial.println("PINO  GPIO  RESULTADO                                   | NO CODIGO DO INNOVAROOM");
  for (int i = 0; i < NUM_PINOS; i++) {
    const Pino &p = PINOS[i];
    int valor;
    int d = diagnosticar(p, valor);
    const char *txt;
    if (d == -1) txt = valor == HIGH ? "HIGH (so entrada: sem pull, pode flutuar)" : "LOW  (so entrada: sem pull, pode flutuar)";
    else if (d == 0) txt = "solto: nada ligado, ou LED/saida comum";
    else if (d == 1) txt = "LIGADO NO GND (ex.: switch fechado)";
    else if (d == 2) txt = "PUXADO P/ CIMA (ex.: IN do rele, DY50)";
    else txt = "instavel (mexa no fio e leia de novo)";
    Serial.printf("%-5s %4d  %-43s | %s\n", p.nome, p.gpio, txt, p.noCodigo);
  }
  Serial.println("Dica: switch NF solto (sem chave) aparece LIGADO NO GND; com a chave, aparece solto.");
  Serial.println("Rele e LED nao da para ver lendo: use o comando a ou t.");
}

bool chegouTecla() {
  if (!Serial.available()) return false;
  while (Serial.available()) Serial.read();
  return true;
}

void monitorar() {
  int ultimo[NUM_PINOS];
  for (int i = 0; i < NUM_PINOS; i++) {
    const Pino &p = PINOS[i];
    pinMode(p.gpio, p.soEntrada ? INPUT : INPUT_PULLUP);
  }
  delay(5);
  for (int i = 0; i < NUM_PINOS; i++) ultimo[i] = digitalRead(PINOS[i].gpio);
  Serial.println();
  Serial.println("Monitorando... aperte e solte os micro switches. Digite qualquer coisa para parar.");
  while (!chegouTecla()) {
    for (int i = 0; i < NUM_PINOS; i++) {
      const Pino &p = PINOS[i];
      if (ehDY50(p.gpio)) continue;  // a linha do DY50 muda sozinha
      int v = digitalRead(p.gpio);
      if (v != ultimo[i]) {
        delay(20);  // debounce
        v = digitalRead(p.gpio);
        if (v != ultimo[i]) {
          Serial.printf("%-5s (GPIO %d) mudou para %s   | no codigo: %s\n",
                        p.nome, p.gpio, v == HIGH ? "HIGH" : "LOW ", p.noCodigo);
          ultimo[i] = v;
        }
      }
    }
    delay(5);
  }
  for (int i = 0; i < NUM_PINOS; i++) pinMode(PINOS[i].gpio, INPUT);
  Serial.println("Parou de monitorar.");
}

// Liga um pino como saída por um tempo, se for seguro.
void testarSaida(int gpio) {
  const Pino *p = acharPino(gpio);
  if (!p) { Serial.printf("GPIO %d nao existe nesta placa ou nao e testavel.\n", gpio); return; }
  if (p->soEntrada) { Serial.printf("%s e so entrada: nao liga LED nem rele.\n", p->nome); return; }
  if (ehDY50(gpio)) { Serial.printf("%s e do DY50: nao testo como saida.\n", p->nome); return; }
  if (ehSwitch(gpio)) { Serial.printf("%s e de micro switch: nao testo como saida (use o comando m).\n", p->nome); return; }
  int valor;
  if (!ehLed(gpio) && diagnosticar(*p, valor) == 1) {
    Serial.printf("%s esta ligado no GND (provavelmente um switch): nao ligo, para nao dar curto.\n", p->nome);
    return;
  }
  Serial.printf(">> %s (GPIO %d) - no codigo: %s\n", p->nome, gpio, p->noCodigo);
  // 1) HIGH: liga LED e rele "ativo em HIGH"
  Serial.printf("   [1/2] %s em HIGH por %.1f s... clicou/acendeu?\n", p->nome, TEMPO_SAIDA_MS / 1000.0);
  digitalWrite(gpio, HIGH);
  pinMode(gpio, OUTPUT);
  digitalWrite(gpio, HIGH);
  delay(TEMPO_SAIDA_MS);
  // 2) LOW: liga rele "ativo em LOW" (LED de catodo comum fica apagado)
  Serial.printf("   [2/2] %s em LOW por %.1f s... clicou agora?\n", p->nome, TEMPO_SAIDA_MS / 1000.0);
  digitalWrite(gpio, LOW);
  delay(TEMPO_SAIDA_MS);
  pinMode(gpio, INPUT);  // solta o pino de novo
}

void testarTodasSaidas() {
  Serial.println();
  Serial.println("Acionando as saidas uma por uma. Fique olhando os reles e LEDs.");
  for (int i = 0; i < NUM_PINOS; i++) {
    const Pino &p = PINOS[i];
    if (p.soEntrada || ehDY50(p.gpio) || ehSwitch(p.gpio) || p.gpio == 12) continue;
    testarSaida(p.gpio);
    delay(800);
  }
  Serial.println("Fim do teste de saidas.");
}

void setup() {
  for (int i = 0; i < NUM_PINOS; i++) pinMode(PINOS[i].gpio, INPUT);  // tudo desligado
  Serial.begin(115200);
  delay(500);
  ajuda();
  lerTodos();
}

void loop() {
  if (!Serial.available()) return;
  delay(30);  // espera o comando inteiro chegar
  char cmd[16];
  int n = 0;
  while (Serial.available() && n < 15) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') continue;
    cmd[n++] = c;
  }
  cmd[n] = '\0';
  while (Serial.available()) Serial.read();
  if (n == 0) return;
  char c = cmd[0];
  if (c == 'l' || c == 'L') lerTodos();
  else if (c == 'm' || c == 'M') monitorar();
  else if (c == 'a' || c == 'A') testarTodasSaidas();
  else if (c == 't' || c == 'T') testarSaida(atoi(cmd + 1));
  else ajuda();
}
