# 🔥 Fogo — Simulação de Fogo no Terminal

Uma simulação de fogo em tempo real renderizada inteiramente no terminal usando códigos de escape ANSI e RGB true-color (24 bits). Inspirado no clássico **efeito de fogo do DOOM**, este projeto recria o icônico algoritmo de chamas em C++ com recursos adicionais como física de vento e geração de fagulhas aleatórias.

---

## ✨ Funcionalidades

- 🎨 **Paleta true-color** — gradiente suave de preto → vermelho → laranja → amarelo → branco usando códigos ANSI RGB de 24 bits
- 💨 **Física de vento** — vento direcional que influencia a propagação das chamas
- ✨ **Fagulhas aleatórias** — pontos de calor caóticos injetados ligeiramente acima da base para simular o comportamento real do fogo
- 📺 **Renderização de alta resolução** — usa o caractere Unicode `▄` (metade inferior do bloco) para dobrar a resolução vertical, renderizando 2 linhas de calor por linha do terminal
- ⚡ **~30 FPS** — roda a aproximadamente 30 quadros por segundo (33ms de delay por frame)
- 🧱 **Zero dependências externas** — utiliza apenas a biblioteca padrão do C++

---

## 🗂️ Estrutura do Projeto

```
fogo/
├── include/
│   └── fogo.hpp        # Declarações da API pública
├── src/
│   ├── main.cpp        # Ponto de entrada: loop principal e temporização
│   └── fogo.cpp        # Núcleo da simulação: paleta, física, renderização
└── README.md
```

### Visão Geral dos Arquivos

| Arquivo | Responsabilidade |
|---------|-----------------|
| `include/fogo.hpp` | Cabeçalho com as três declarações de funções públicas |
| `src/main.cpp` | Inicializa a paleta, limpa a tela, oculta o cursor e executa o loop de renderização |
| `src/fogo.cpp` | Implementa toda a lógica do fogo: geração da paleta de cores, propagação de calor, sistema de fagulhas e renderização no terminal |

---

## ⚙️ Como Funciona

A simulação é baseada no **algoritmo de fogo do DOOM**, adaptado para o terminal com diversas melhorias.

### 1. O Grid de Calor

O fogo é armazenado como uma grade 2D de inteiros:

```
WIDTH  = 80  colunas
HEIGHT = 60  linhas
```

Cada célula armazena um **valor de calor** de `0` (frio/preto) a `MAX_HEAT = 35` (branco incandescente). A linha inferior é a fonte de calor, e o calor se propaga para cima com decaimento.

### 2. Paleta de Cores (`iniciarPaleta`)

Um gradiente de 36 cores é pré-computado como sequências de escape ANSI true-color:

| Faixa de Calor | Transição de Cor |
|----------------|-----------------|
| `0`            | Preto (apagado) |
| `1–12`         | Preto → Vermelho |
| `13–24`        | Vermelho → Laranja/Amarelo |
| `25–35`        | Amarelo → Branco |

Tanto as sequências de **fundo** (`\x1b[48;2;R;G;Bm`) quanto de **primeiro plano** (`\x1b[38;2;R;G;Bm`) são pré-computadas para cada nível de calor.

### 3. Física do Fogo (`atualizarFisicaFogo`)

A cada frame, três etapas ocorrem:

**Etapa 1 — Base oscilante:**
A linha inferior é aleatorizada entre `MAX_HEAT - 3` e `MAX_HEAT` para criar uma fonte de calor cintilante.

**Etapa 2 — Fagulhas caóticas:**
Com 8% de chance por frame, uma fagulha aleatória de calor máximo é injetada de 2 a 6 linhas acima da base, simulando brasas saltando da chama.

**Etapa 3 — Propagação com vento:**
O calor se propaga para cima com um viés horizontal aleatório somado ao deslocamento do vento:

```
desvio = rand(-1, +1) + direcaoVento
```

Um decaimento de 0 a 2 é subtraído do valor de calor à medida que ele sobe, simulando a chama esfriando conforme se eleva.

### 4. Renderização (`renderizarFogo`)

O renderizador usa o caractere `▄` (U+2584 LOWER HALF BLOCK) para renderizar **duas linhas por linha do terminal**:

- A **cor de fundo** representa a célula **superior**
- A **cor de primeiro plano** representa a célula **inferior**

Isso efetivamente reduz pela metade a altura necessária no terminal, alcançando 60 linhas de fogo em apenas 30 linhas de saída. O cursor é redefinido para o topo (`\x1b[H`) a cada frame sem limpar a tela, evitando cintilação.

---

## 🚀 Como Começar

### Pré-requisitos

- Um compilador compatível com C++11 (`g++`, `clang++`)
- Um terminal com suporte a **true-color (24 bits)** e **codificação UTF-8**
  - ✅ Alacritty, Kitty, iTerm2, GNOME Terminal, Windows Terminal
  - ⚠️ O `cmd.exe` clássico e alguns clientes SSH podem não suportar true-color

### Compilação

```bash
# Entre na pasta do projeto
cd fogo

# Compile
g++ -std=c++11 -O2 src/main.cpp src/fogo.cpp -o fogo_exec

# Execute
./fogo_exec
```

Ou em uma única linha:

```bash
g++ -std=c++11 -O2 src/main.cpp src/fogo.cpp -o fogo_exec && ./fogo_exec
```

### Encerrando

Pressione `Ctrl+C` para sair. O cursor ficará oculto se a execução for interrompida; restaure-o com:

```bash
echo -e "\x1b[?25h"
```

---

## 🎛️ Configuração e Personalização

Todos os parâmetros principais são definidos como constantes no topo de `src/fogo.cpp`:

```cpp
const int WIDTH    = 80;       // Largura do grid (colunas)
const int HEIGHT   = 60;       // Altura do grid (linhas)
const int MAX_HEAT = 35;       // Valor máximo de calor (tamanho da paleta - 1)
```

### Direção do Vento

O vento é controlado pela variável `vento` em `main.cpp`:

```cpp
int vento = 1;   // Positivo = vento soprando para a direita
                 // Negativo = vento soprando para a esquerda
                 // Zero     = sem vento (chama vertical)
```

### Frequência de Fagulhas

Em `atualizarFisicaFogo`, ajuste a chance de fagulha:

```cpp
if (rand() % 100 < 8)   // 8% de chance por frame → aumente para um fogo mais selvagem
```

### Taxa de Quadros

Em `main.cpp`, altere a duração do sleep:

```cpp
this_thread::sleep_for(chrono::milliseconds(33));  // ~30 FPS
// Use 16 para ~60 FPS, ou 50 para ~20 FPS
```

---

## 🔬 O Algoritmo em Detalhes

O algoritmo de fogo clássico do DOOM funciona assim:

1. Define a linha inferior com calor máximo.
2. Para cada outro pixel, calcula o novo valor de calor como a **média do pixel abaixo** menos um pequeno decaimento aleatório.
3. A leve aleatoriedade horizontal cria o cintilamento lateral natural.

Este projeto estende o original com:

- **Renderização ANSI true-color** em vez de uma paleta fixa de 8 cores
- **Truque do half-block Unicode** para dobrar a resolução vertical
- **Vento direcional** como viés horizontal persistente
- **Injeção de fagulhas aleatórias** acima da base da chama

---

## 🧩 Referência da API

A API pública está definida em `include/fogo.hpp`:

```cpp
// Inicializa a paleta de cores (chamar uma vez antes do loop)
void iniciarPaleta();

// Avança a simulação em um frame
// direcaoVento: direção do vento (-1 = esquerda, 0 = nenhum, 1 = direita)
void atualizarFisicaFogo(int direcaoVento);

// Renderiza o frame atual no stdout
void renderizarFogo();
```

---

## 📋 Requisitos

| Requisito | Detalhes |
|-----------|---------|
| Padrão C++ | C++11 ou superior |
| Dependências | Nenhuma (apenas stdlib) |
| Terminal | True-color (24 bits) + UTF-8 |
| Testado em | Linux, macOS |

---

## 🧠 Inspiração e Referências

- [DOOM Fire Effect](https://fabiensanglard.net/doom_fire_psx/) por Fabien Sanglard — análise original do algoritmo de fogo do PSX DOOM
- [ANSI Escape Codes](https://en.wikipedia.org/wiki/ANSI_escape_code) — referência para sequências de cores no terminal
- [Unicode Block Elements](https://www.compart.com/en/unicode/block/U+2580) — o caractere `▄` e similares

---

## 📄 Licença

Este projeto é distribuído sob a **Licença MIT**. Sinta-se à vontade para usar, modificar e distribuir.

---
## 👤 Autor
 DAVI AFONSO

# FogoCpp
