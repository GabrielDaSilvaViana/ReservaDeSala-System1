# Tutorial: rodando o InnovaRoom do zero

Este guia é para quem nunca rodou o projeto. Ele vai do zero até o armário abrindo pelo site, passo a passo, no Windows.

São duas partes:

- **Parte A, o site:** roda no computador, com VS Code, Node.js e MySQL.
- **Parte B, o armário:** roda no ESP32, com a Arduino IDE.

A Parte A funciona sozinha, sem o armário: a abertura da trava aparece só como animação na tela. A Parte B liga o armário de verdade.

---

## O que instalar antes

| Programa | Para quê | Onde baixar |
|---|---|---|
| **Visual Studio Code** | Abrir o projeto e rodar os comandos | code.visualstudio.com |
| **Node.js (versão LTS)** | Rodar o servidor do site | nodejs.org |
| **MySQL Community** (com o **MySQL Workbench**) | Banco de dados | dev.mysql.com/downloads/installer |
| **Arduino IDE 2** | Gravar o código no ESP32 (só para a Parte B) | arduino.cc/en/software |

Dicas de instalação:

- **Node.js:** vá clicando em "Next" até o fim, sem mudar nada.
- **MySQL:** na instalação ele pede uma **senha para o usuário `root`**. Anote essa senha, porque você vai precisar dela no passo 4.
- **Depois de instalar tudo, reinicie o computador.** Assim o VS Code passa a enxergar o Node.js.

---

## Parte A: o site

### 1. Pegar o projeto

- **Pelo GitHub:** entre no repositório, clique no botão verde **Code › Download ZIP** e extraia o arquivo numa pasta, por exemplo na Área de Trabalho.
- **Pelo zip da versão final:** só extraia.

### 2. Abrir no VS Code

1. Abra o VS Code.
2. Vá em **Arquivo › Abrir Pasta...** e escolha a pasta do projeto. É a que tem o arquivo `server.js` dentro.
3. Se aparecer "Você confia nos autores desta pasta?", clique em **Sim, confio**.
4. Abra o terminal: **Terminal › Novo Terminal** (ou `Ctrl + '`). Ele aparece na parte de baixo da tela.

Todos os comandos abaixo são digitados **nesse terminal**, seguidos de **Enter**.

### 3. Instalar as dependências

```bash
npm install
```

Só precisa fazer isso **uma vez**. Se a pasta `node_modules` já existir, pode pular.

### 4. Criar o arquivo de configuração (`.env`)

1. No painel da esquerda do VS Code, procure o arquivo **`.env`**.
   - **Se ele não existir:** clique com o botão direito em **`.env.example`**, escolha **Copiar** e depois **Colar**, e renomeie a cópia para **`.env`** (com o ponto na frente).
2. Abra o `.env` e preencha:

   ```
   DB_PASSWORD=a senha do root que você criou na instalação do MySQL
   ADMIN_SENHA=admin123
   ```

3. Salve com `Ctrl + S`.

O `.env` tem senhas, por isso ele **nunca vai para o GitHub**.

### 5. Criar o banco de dados

Só na **primeira vez**:

```bash
npm run banco:recriar
```

⚠️ Esse comando **apaga e recria** o banco inteiro. Se você rodar de novo depois de usar o sistema, perde as reservas e os professores cadastrados.

Também dá para fazer pelo MySQL Workbench: abra `database/database.sql` e clique no raio ⚡ para executar.

### 6. Ligar o site

```bash
npm start
```

Quando aparecer a mensagem de que o servidor está rodando, abra o navegador em:

**http://localhost:3000**

- **Para desligar:** clique no terminal e aperte `Ctrl + C`.
- **Para ligar de novo:** `npm start`.
- **Área do administrador:** engrenagem no canto de cima. Usuário `admin`, senha `admin123` (ou a que estiver em `ADMIN_SENHA`).

Pronto: o site já funciona. Sem o armário ligado, quando o professor ocupa a sala, a trava abrindo aparece só como animação.

---

## Parte B: o armário (ESP32)

### 7. Preparar a Arduino IDE (uma vez só)

1. **Placa ESP32:** abra a Arduino IDE, vá em **Ferramentas › Placa › Gerenciador de Placas**, procure **esp32** e instale o pacote **"esp32 by Espressif Systems"**.
2. **Biblioteca do leitor de digital:** vá em **Ferramentas › Gerenciar Bibliotecas**, procure **Adafruit Fingerprint** e instale a **"Adafruit Fingerprint Sensor Library"**.

### 8. Configurar o Wi-Fi do ESP32

1. Na pasta do projeto, entre em `esp32/solenoid_arduino/`.
2. Se não existir o arquivo **`secrets.h`**, copie o **`secrets.example.h`** e renomeie a cópia para **`secrets.h`**.
3. Abra o `secrets.h` (pode ser pelo VS Code) e preencha:

   ```c
   #define WIFI_SSID     "nome exato da rede Wi-Fi"
   #define WIFI_PASSWORD "senha da rede"
   #define ESP32_TOKEN   "uma senha qualquer, ex.: innova123"
   ```

4. Salve.

Regras do Wi-Fi do ESP32 (importante):

- **O ESP32 só conecta em rede de 2,4 GHz.** Rede só de 5 GHz não aparece para ele.
- **O computador do site e o ESP32 precisam estar na mesma rede.** Pode ser uma rede separada só para o armário (por exemplo, uma rede de IoT da escola), desde que o computador também esteja conectado nela. Se o computador estiver em outra rede, o site não consegue falar com o armário.
- **Sem rede boa por perto?** Use o roteador do celular em 2,4 GHz e conecte o computador nele também.
- **O nome da rede e a senha diferenciam maiúsculas de minúsculas.**

### 9. Gravar o código no ESP32

1. Ligue o ESP32 no computador com um **cabo USB de dados**. Cabo só de carregar não funciona.
2. Na Arduino IDE: **Arquivo › Abrir** e escolha `esp32/solenoid_arduino/solenoid_arduino.ino`.
3. **Ferramentas › Placa:** escolha **ESP32 Dev Module**.
4. **Ferramentas › Porta:** escolha a porta **COM** que apareceu quando você ligou o cabo (ex.: COM8).
5. Clique na seta **→ (Carregar)** e espere aparecer **"Done uploading"**.

Se der **"Failed to connect to ESP32"**, clique em Carregar de novo e, quando aparecer "Connecting.....", **segure o botão BOOT** da placa até começar a gravar.

O código fica salvo no ESP32. Depois de gravado, ele roda sozinho toda vez que a placa liga, sem precisar do computador nem do Monitor Serial.

### 10. Usar o Monitor Serial

O Monitor Serial mostra o que o ESP32 está fazendo e deixa você testar as peças.

1. **Ferramentas › Monitor Serial** (ou o ícone de lupa no canto de cima, à direita).
2. No canto da janela, escolha a velocidade **115200 baud**.
3. Aperte o botão **RST** (ou EN) da placa para ver o começo das mensagens.

O que deve aparecer:

- **A versão do código:** deve começar com `30/11/2026 - FINAL`.
- **`[WIFI] Conectado! IP: 192.168.x.x`:** anote esse IP, porque você vai precisar dele no próximo passo.
- **`Leitor DY50: ENCONTRADO`:** só aparece se o leitor de digital estiver ligado.

Comandos de teste: digite na caixa de cima do Monitor Serial e aperte Enter.

| Comando | O que faz |
|---|---|
| `1`, `2` ou `3` | Destrava a solenoide 1, 2 ou 3 |
| `0` | Trava todas |
| `i` | Mostra o estado de tudo: Wi-Fi, IP, switches (chave no lugar ou não) |
| `c` | Testa os LEDs: acende cada cor de cada LED, uma por vez |
| `d`, `d2`, `d3` | Simula a devolução da chave da solenoide 1, 2 ou 3 |
| `l` | Lê uma digital no DY50 |
| `r` | Procura o DY50 de novo (depois de mexer nos fios) |

### 11. Ligar o site ao armário

1. Abra o `.env` no VS Code e preencha:

   ```
   ESP32_HOST=o IP que apareceu no Monitor Serial
   ESP32_TOKEN=o mesmo valor que você colocou no secrets.h
   SOLENOIDE_MODO=hardware
   DIGITAL_LEITOR=esp32
   ```

   Se o leitor de digital não estiver ligado, use `DIGITAL_LEITOR=manual`. Assim o código da digital é digitado na tela.

2. Salve, desligue o site (`Ctrl + C` no terminal) e ligue de novo (`npm start`).
3. **Teste:** faça uma reserva, ocupe a sala e veja o compartimento abrir.

### 12. Deixar o armário ligado sem o computador no USB

- **Alimentação do ESP32:** um carregador de celular de **5 V e pelo menos 2 A** no USB da placa já basta. Não ligue 12 V no pino VIN, porque queima o regulador da placa.
- **Servidor:** o computador com o site (`npm start`) precisa continuar ligado e na mesma rede Wi-Fi. Ele não precisa estar ligado no ESP32 por cabo.
- **IP:** o IP do ESP32 pode mudar quando ele reconecta. Se o site parar de abrir o armário, veja o IP novo no Monitor Serial (comando `i`) e atualize o `ESP32_HOST` no `.env`.

---

## Quando algo dá errado

| Problema | O que fazer |
|---|---|
| `npm` não é reconhecido como comando | O Node.js não foi instalado, ou o VS Code foi aberto antes da instalação. Instale o Node.js e reinicie o computador. |
| `Access denied for user 'root'` | A senha em `DB_PASSWORD` no `.env` está diferente da senha do MySQL. |
| `Unknown database 'innovaroom'` | O banco ainda não foi criado. Rode `npm run banco:recriar`. |
| `EADDRINUSE` ou "porta 3000 em uso" | O site já está rodando em outro terminal. Feche o outro, ou aperte `Ctrl + C` nele. |
| A câmera não abre (rosto ou QR code) | Abra o site por **http://localhost:3000**. Pelo IP da rede, o navegador bloqueia a câmera. |
| A porta COM do ESP32 não aparece na Arduino IDE | Troque o cabo USB (tem que ser de dados). Se continuar, instale o driver **CP210x** ou **CH340**, conforme o chip da placa. |
| `[WIFI] Nao conectou` | Confira o nome e a senha no `secrets.h` e se a rede é de 2,4 GHz. |
| `Association refused temporarily` no Monitor Serial | O roteador recusou o ESP32 por um tempo. Espere um pouco e aperte RST. Se continuar, reinicie o roteador ou use o roteador do celular. |
| "Não foi possível comunicar com o ESP32" no site | O IP mudou, ou o computador e o ESP32 estão em redes diferentes. Veja o IP com `i` no Monitor Serial e confira o `ESP32_HOST`. |
| O relé acende o LED mas não dá o clique | O VCC do módulo relé tem que estar no **5V (VIN)**, não no 3V3, e com o jumper JD-VCC encaixado. |
| LED com a cor trocada, ou switch lendo ao contrário | Ajuste no bloco **"AJUSTE AQUI"**, no começo do `solenoid_arduino.ino`. Veja também o [docs/HARDWARE.md](HARDWARE.md). |

A ligação de cada fio (relés, solenoides, switches, LEDs e DY50) está em **[docs/HARDWARE.md](HARDWARE.md)** e no desenho **`docs/esquema-3-solenoides.png`**.
