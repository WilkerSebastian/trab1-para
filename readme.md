# Trabalho de Programação Paralela

Este repositorio tem o código dop trabalho de programação paralea, onde foi implementado splitsort usando MPI.

---
### Pré-requisitos

Para compilar e executar este projeto, você precisará ter os seguintes pacotes instalados no seu sistema:

- GCC: O compilador padrão para C.
- Lua: O interpretador para executar o script de build.
- Open MPI: Uma implementação do padrão MPI, necessária para compilar e executar o código paralelo.
---
### Como Usar

Todas as ações são executadas através do script make.lua. O formato geral do comando é:
lua make.lua [comando] [opções...]

#### Compilação
Compilar a versão sequencial:

```bash
lua make.lua seq
```

Compilar a versão paralela:

```bash

lua make.lua par
```

Execução Simples
Executar a versão sequencial (com o arquivo de teste base.in.txt):

```bash
lua make.lua seq --run
```

Executar a versão paralela com N processadores (com o arquivo de teste base.in.txt):


```base
lua make.lua par --run 4
```

#### Testes
A suíte de testes executa o programa com várias entradas (base, 8, 16, 32... 10000000) e verifica se a saída está correta, além de exibir o tempo de execução registrado no arquivo performace.txt.

Testar a versão sequencial:

```bash
lua make.lua test seq
```
Testar a versão paralela com N processos:

```bash
lua make.lua test par 4
```
Saída esperada:

✅ Teste base linhas passou [0.000004s]
✅ Teste 8 linhas passou [0.000004s]
...
#### Geração de Entradas
Você pode gerar seus próprios arquivos de teste com o comando random.

Gerar um arquivo com uma quantidade específica de linhas em um caminho:
lua make.lua random [numero_de_linhas] [caminho_do_arquivo]

```bash
lua make.lua random 500000 test/500k.in.txt
```