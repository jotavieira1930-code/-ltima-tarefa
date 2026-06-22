# 🎛️ Central de experiências com Raspberry Pi Pico W

Projeto final desenvolvido em **C** para reunir três experiências de sistemas
embarcados em uma única aplicação: controle de LEDs pelo joystick, reprodução
de melodia com buzzer PWM e efeito de brilho em LED RGB.

Tudo é acessado por um menu no display OLED e controlado pelo próprio
joystick. É só navegar, apertar e testar. 🚀

## ✨ O que o projeto oferece

O menu principal apresenta três opções:

1. **Joystick LED**  
   Os eixos X e Y do joystick controlam, por PWM, a intensidade de dois canais
   do LED RGB.

2. **Buzzer PWM**  
   O buzzer reproduz uma sequência de notas inspirada no tema de Star Wars.
   A reprodução pode ser interrompida ao pressionar o joystick.

3. **LED RGB**  
   Um canal do LED RGB aumenta e diminui o brilho suavemente, criando um efeito
   de pulsação.

Em todas as opções, o OLED mostra qual experiência está sendo executada. Ao
pressionar novamente o joystick, o programa retorna ao menu principal.

## 🧠 Fluxo de uso

```text
Liga a Pico W
      |
      v
Menu no OLED
      |
      +-- Joystick LED -> controla brilho -> botão -> volta ao menu
      |
      +-- Buzzer PWM   -> toca melodia   -> botão -> volta ao menu
      |
      +-- LED RGB      -> pulsa o brilho -> botão -> volta ao menu
```

## 🔌 Mapeamento dos pinos

| Componente | Pino |
| --- | ---: |
| Joystick - eixo X | GPIO 26 / ADC0 |
| Joystick - eixo Y | GPIO 27 / ADC1 |
| Botão do joystick | GPIO 22 |
| LED RGB - canal vermelho | GPIO 11 |
| LED RGB - canal verde | GPIO 12 |
| LED RGB - canal azul | GPIO 13 |
| Buzzer | GPIO 21 |
| OLED - SDA | GPIO 14 |
| OLED - SCL | GPIO 15 |

### Display OLED

| Configuração | Valor |
| --- | --- |
| Controlador | SSD1306 |
| Resolução | 128 × 64 pixels |
| Interface | I2C 1 |
| Frequência | 400 kHz |
| Endereço | `0x3C` |

> [!NOTE]
> O botão do joystick usa o resistor pull-up interno da Pico W. Por isso, o
> pressionamento é detectado quando o GPIO 22 fica em nível lógico baixo.

## 📁 Estrutura do projeto

```text
.
├── UltimaTarefa.c          # Menu, leitura do joystick e fluxo principal
├── joystick_led.c/.h       # Controle de brilho pelos eixos do joystick
├── buzzer_pwm.c/.h         # Geração das notas musicais por PWM
├── led_rgb.c/.h            # Efeito de pulsação no LED RGB
├── ssd1306.c/.h            # Driver do display OLED
├── font.h                  # Fonte usada pelo display
├── CMakeLists.txt          # Configuração da compilação
├── pico_sdk_import.cmake   # Importação do Raspberry Pi Pico SDK
└── README.md               # Documentação
```

## 🛠️ Tecnologias e conceitos

- Linguagem C
- Raspberry Pi Pico SDK
- ADC para leitura analógica do joystick
- PWM para LEDs e buzzer
- Comunicação I2C
- Display OLED SSD1306
- CMake e Ninja
- Visual Studio Code

## 🚀 Como compilar no VS Code

1. Instale a extensão oficial **Raspberry Pi Pico**.
2. Clone este repositório:

   ```bash
   git clone https://github.com/jotavieira1930-code/-ltima-tarefa.git
   ```

3. Abra a pasta clonada no VS Code.
4. Confirme que a placa selecionada é `pico_w`.
5. No painel **Raspberry Pi Pico Project**, clique em **Compile Project**.
6. Ao final, localize o arquivo `build/UltimaTarefa.uf2`.

## 💾 Como gravar na Pico W

1. Desconecte a placa do USB.
2. Segure o botão **BOOTSEL**.
3. Conecte o cabo USB e solte o botão.
4. Aguarde a unidade `RPI-RP2` aparecer.
5. Copie `build/UltimaTarefa.uf2` para essa unidade.

A placa reiniciará e abrirá o menu no OLED. 🎉

## 🔍 Como o código está dividido

- `mostrar_menu()` desenha as três opções e o indicador da opção atual.
- `navegar_menu()` interpreta o eixo Y e movimenta a seleção.
- `joystick_pressionado()` detecta a confirmação pelo botão.
- `joystick_led_program()` converte as leituras ADC em níveis de PWM.
- `play_star_wars()` percorre as notas e controla o buzzer.
- `rgb_led_program()` cria o efeito de aumento e redução do brilho.

## 🧹 Organização do repositório

Arquivos gerados automaticamente, como `build`, configurações locais do VS
Code e binários de compilação, não são versionados. Assim, o repositório fica
leve e pode ser aberto em outros computadores sem carregar caminhos da máquina
original.

## 💡 Próximos passos

- Mostrar no OLED os valores X e Y do joystick.
- Adicionar ícones para cada item do menu.
- Aplicar debounce mais preciso ao botão.
- Criar uma opção para ajustar o volume ou a velocidade da melodia.
- Usar uma máquina de estados para evitar funções bloqueantes.

## 📚 Créditos

O driver SSD1306 presente em `ssd1306.c` e `ssd1306.h` foi criado por
[David Schramm](https://github.com/daschr) e é distribuído sob a licença MIT,
conforme indicado nos próprios arquivos.

---

Uma pequena central de testes para explorar entradas, saídas e muita coisa
legal que a Pico W consegue fazer. 💡
