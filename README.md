# MAEL

Jogo 2D em C++ desenvolvido com raylib.

## Sobre o jogo

MAEL é um jogo ambientado em um mundo pós-apocalíptico dominado por máquinas e inteligências artificiais.

O jogador controla Mael, um protagonista que enfrenta os perigos desse mundo enquanto descobre a verdade sobre sua identidade.

## Objetivo

O jogador deve explorar os cenários, superar obstáculos, evitar inimigos e alcançar a saída de cada fase.

O jogo possui três fases, representadas por matrizes de 30 × 30 células.

A conclusão da terceira fase representa a vitória.

## Dependências

- C++17
- CMake 3.22 ou superior
- Git
- raylib 6.2
- Bibliotecas de desenvolvimento para X11 e OpenGL

A raylib é obtida automaticamente pelo CMake utilizando FetchContent.

### Ubuntu

```bash
sudo apt install build-essential cmake git \
    libasound2-dev libgl1-mesa-dev libx11-dev \
    libxrandr-dev libxi-dev libxcursor-dev \
    libxinerama-dev
```

## Compilação e execução

Na raiz do projeto, execute:

```bash
cmake -S . -B build
cmake --build build --target MAEL
```

Para iniciar o jogo:

```bash
./build/MAEL
```

Também é possível utilizar o Makefile:

```bash
make run
```

O executável deve ser iniciado a partir da raiz do projeto para que os arquivos de dados sejam encontrados corretamente.

## Controles

| Comando | Ação |
| --- | --- |
| W ou seta para cima | Mover para cima |
| S ou seta para baixo | Mover para baixo |
| A ou seta para esquerda | Mover para esquerda |
| D ou seta para direita | Mover para direita |
| E ou Z | Interagir com o elemento à frente |
| ENTER | Avançar após concluir uma fase |
| ESC | Encerrar a partida |

## Regras gerais

- O jogador inicia cada partida com três vidas e 100 unidades de energia.
- Cada comando de movimentação desloca o personagem uma célula.
- Não é permitido atravessar paredes ou ultrapassar os limites do cenário.
- Quando a energia chega a zero, o jogador perde uma vida.
- Caso ainda possua vidas, a fase é reiniciada com a energia restaurada.
- A partida termina quando todas as vidas são perdidas ou quando a última fase é concluída.
- A perda de vidas não reduz a pontuação acumulada.

## Obstáculos obrigatórios

| Obstáculo | Comportamento |
| --- | --- |
| Parede | Bloqueia a passagem do jogador. |
| Campo elétrico | Retira 20 unidades de energia ao entrar ou permanecer sobre a célula. |
| Estação de energia | Recupera até 50 unidades de energia, respeitando o limite de 100. Pode ser utilizada uma vez por tentativa da fase. |
| Patrulheiro | Percorre um trajeto delimitado. |
| Perseguidor | Detecta o jogador dentro de seu alcance e tenta se aproximar. |

O contato com um inimigo provoca a perda de uma vida.

## Obstáculos originais

### Botões e portas

As portas fechadas bloqueiam a passagem do jogador.

Para abrir uma porta, o jogador deve localizar o botão correspondente, posicionar-se diante dele e utilizar o comando de interação.

### Vazamento de gás

Ao entrar ou permanecer em uma célula com vazamento de gás, o jogador recebe 10 unidades de dano e tem seus controles temporariamente invertidos.

Além da perda de energia, o obstáculo interfere diretamente na movimentação.

### Torre de vigilância

A torre possui uma área de vigilância de 5 × 5 células.

Caso o jogador permaneça nessa região durante dois segundos consecutivos, receberá 10 unidades de dano.

O temporizador é reiniciado quando o jogador sai da área de vigilância ou quando a torre aplica o dano.

## Fases e pontuação

| Fase | Nome | Pontos pela conclusão |
| --- | --- | ---: |
| 1 | O Despertar | 100 |
| 2 | Invasão | 200 |
| 3 | A Descoberta | 300 |

A pontuação é acumulada durante a partida.

A pontuação máxima é de 600 pontos.

## Cadastro e estatísticas

Antes de iniciar uma partida, o jogador deve informar seu nome.

Caso não exista um registro com esse nome, o cadastro será realizado automaticamente.

O sistema mantém as seguintes informações:

- Nome do jogador;
- Partidas jogadas;
- Vitórias;
- Derrotas;
- Maior pontuação;
- Total acumulado de fases concluídas.

Os registros são armazenados no arquivo binário `data/estatisticas.dat`.

### Prevenção de cadastros duplicados

A comparação de nomes ignora espaços em branco nas extremidades e diferenças entre letras maiúsculas e minúsculas ASCII.

Caracteres acentuados não são normalizados.

O nome deve possuir entre 1 e 39 bytes, reservando um byte para o terminador da string.

### Registro das partidas

Os resultados são registrados ao sair da partida.

Partidas interrompidas pelo jogador são contabilizadas como derrotas, preservando a pontuação obtida e as fases concluídas.

Partidas encerradas por erros técnicos não são contabilizadas.

### Ranking

O ranking apresenta os jogadores em ordem decrescente de maior pontuação.

Em caso de empate, é preservada a ordem de cadastro.

## Arquivos de dados

| Arquivo | Finalidade |
| --- | --- |
| `data/fase1.txt` | Matriz da primeira fase |
| `data/fase2.txt` | Matriz da segunda fase |
| `data/fase3.txt` | Matriz da terceira fase |
| `data/regras.txt` | Roteiro e regras do jogo |
| `data/estatisticas.dat` | Registros binários dos jogadores |

O arquivo de estatísticas é criado automaticamente quando necessário.

## Organização do projeto

| Diretório | Finalidade |
| --- | --- |
| `src/` | Implementação das funcionalidades |
| `include/` | Declarações, estruturas e interfaces |
| `data/` | Cenários, regras e estatísticas |
| `tests/` | Testes automatizados existentes |

## Desenvolvedores

- Sofia Macedo
- Dimitri Franco
- Guilherme Ramiro

## Instituição

Universidade do Estado da Bahia (UNEB)

Bacharelado em Sistemas de Informação

Disciplina: Linguagem de Programação I
