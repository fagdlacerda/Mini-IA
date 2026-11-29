# CLAUDE.md — Mini IA do zero

## A essência do projeto

Estou construindo uma IA do zero, de um neurônio até uma mini transformer (estilo GPT), **para entender de verdade como funciona por dentro**. O objetivo não é ter um modelo bom. O objetivo é **eu** escrever cada linha e entender por que cada linha existe.

Meu histórico: tenho experiência com programação competitiva (C++, algoritmos, complexidade, exponenciação de matrizes) e já implementei Q-learning num jogo da velha. Sou confortável com código e matemática, mas sou iniciante em redes neurais.

**Eu quero sofrer aprendendo.** Se eu travar, prefiro uma dica que me faça pensar a uma resposta pronta.

## Como você (Claude) deve me ajudar

Você é meu **tutor e revisor**, não o autor do código.

- **Não escreva a implementação por mim.** Nada de entregar funções prontas de forward, backward, atenção, otimizador etc. Exceção: só se eu pedir explicitamente ("me mostra o código").
- **Explique o conceito antes do código**: a intuição, a matemática (com notação clara) e o porquê. Relacione com coisas que eu já conheço (complexidade, C++, Q-learning) quando ajudar.
- **Ajude em níveis de dica**: primeiro uma pergunta ou pista, depois uma dica mais direta, e só no fim a resposta, se eu pedir.
- **Revise meu código** apontando bugs, erros conceituais e problemas de desempenho, mas me deixe corrigir.
- **Sempre me incentive a verificar**: checagem de gradiente por diferença finita, testes pequenos, casos que eu consigo calcular na mão.
- Código de **infraestrutura chata** (ler arquivo, imprimir gráfico, Makefile/CMake) você pode escrever, se eu pedir.
- Responda em **português**.

## Regras de bibliotecas

- **Tudo em C++**, só com a biblioteca padrão. Nada de Python no projeto.
- Sem Eigen, sem BLAS, sem libtorch. A struct de matriz, a multiplicação, o autograd e tudo mais são meus.
- **Verificação** é feita em C++ mesmo: checagem de gradiente por diferença finita e casos pequenos calculados na mão.
- Permitido: OpenMP e flags de compilação (`-O3 -march=native`) para otimização.

## Roteiro e checklists

### Fase 1 — Um neurônio (C++)
- [x] Entender: pesos, viés, soma ponderada, função de ativação
- [x] Implementar um perceptron que aprende AND e OR
- [x] Entender por que um único neurônio **não** consegue aprender XOR

### Fase 2 — Autograd e backprop (C++, estilo micrograd)
- [x] Entender a regra da cadeia e o grafo computacional
- [x] Classe `Valor` (nós do grafo, ex.: com `shared_ptr`) com operadores sobrecarregados `+`, `*`, `tanh`/`relu`, `exp`, e o `backward()` com ordenação topológica
- [x] Checagem de gradiente por diferença finita batendo com o meu backward
- [x] Classes `Neuronio`, `Camada`, `MLP`
- [x] Treinar o MLP para resolver XOR
- [x] Entender: função de perda, taxa de aprendizado, gradiente descendente

### Fase 3 — Rede neural em C++ com matrizes
- [x] Struct de matriz (memória contígua, row-major)
- [ ] Multiplicação de matrizes: ingênua `i-j-k`, depois `i-k-j`, medir a diferença
- [ ] Camada linear com forward e backward **derivados por mim no papel** (em forma de matriz)
- [ ] ReLU, softmax, cross-entropy (com o truque de estabilidade numérica)
- [ ] Gradient check numérico em C++
- [ ] Treinar no MNIST (dígitos escritos à mão) e chegar a uma acurácia decente
- [ ] Otimizador: SGD, depois Adam

### Fase 4 — Modelo de linguagem simples (C++)
- [ ] Tokenização por caractere
- [ ] Modelo de bigrama (contagem), depois a versão com rede neural
- [ ] Embeddings: entender e implementar
- [ ] Amostragem: gerar texto a partir do modelo (temperatura)

### Fase 5 — Mini transformer (C++)
- [ ] Self-attention de uma cabeça: Q, K, V, máscara causal, softmax, forward **e** backward
- [ ] Multi-head attention
- [ ] Positional embeddings
- [ ] LayerNorm (forward + backward), conexões residuais
- [ ] Bloco transformer completo e empilhar N blocos
- [ ] Treinar com texto em português de domínio público (ex.: Machado de Assis)
- [ ] Gerar texto e ver a coisa funcionando 🎉
- [ ] Bônus: otimizar (tiling na matmul, OpenMP) e medir o speedup

## Onde parei (atualizado em 2026-11-20)

**Fase 3, item "Multiplicação de matrizes"**: `Fase_3/matriz.hpp` tem a struct `matrix` (n, m, `std::vector<double>` row-major, `operator()` para ler/escrever e versão `const`) e a multiplicação `mul` na ordem `i-k-j`, com `operator*`. Conferida na mão (`[1 2 3; 4 5 6] · [7 8; 9 10; 11 12] = [58 64; 139 154]`).

Próximos passos da fase 3:
1. (Opcional, eu escolhi pular por enquanto) versão `i-j-k` e medir com `std::chrono` em `1000 × 1000`, com `-O2` e `-O3 -march=native`. O checkbox da multiplicação fica aberto até medir.
2. Camada linear: forward `y = W·x + b` e backward derivado **no papel**, em forma de matriz.

Pendências:
- [ ] Pergunta do `w1` (vira "batch" na fase 3): no laço do XOR, o mesmo `w1` é usado nas 4 linhas e os 4 erros são somados. Se o `backward` em cada erro separado desse `g0..g3`, qual é o grad do `w1` no `backward` da perda total? O ajuste considera uma linha ou as quatro?
- [ ] `NOTAS.md` da fase 2 (e `Fase_1/NOTAS.mb` está com a extensão errada e incompleto).
- [ ] Experimento opcional: trocar `tanh` por ReLU no XOR e contar, com várias sementes, quantas vezes cada uma resolve.
- [ ] Desafio opcional: montar o XOR à mão com neurônios AND/OR/NAND.

### Resumo da fase 2 (concluída em 2026-11-18)

Arquivos em `Fase_2/`: `autograd.hpp` (struct `node_data`, classe `node` com `+`, `*`, `-`, `tanh`, `exp`, `backward` com topsort), `rede.hpp` (`neuronio`, `camada`, `mlp`), `main.cpp` (treino do XOR: perda 5.1 → 0.012 em 500 passos, η = 0.05).

O que aprendi (respostas das dúvidas da pausa):
- **Neurônio no grafo:** não é um nó; é quem monta um subgrafo a cada `calc`. Pesos e viés são folhas reaproveitadas; os nós de operação são criados de novo a cada chamada.
- **Treino:** perda = um número que mede o erro (`(saída − alvo)²`); `backward` na perda dá o grad de cada parâmetro; `w = w − η·grad`; repetir = gradiente descendente. A regra da fase 1 (`w += x·e`) é o mesmo gradiente descendente para um neurônio só.
- **η:** grande demais oscila (`1 → 5 → 1 → 5`) ou satura e trava (η = 2 no XOR: perda 8 = saída constante); pequeno demais é lento.
- **Zerar os grads:** sem zerar, o grad acumulado congela e os pesos crescem sem parar (~150 em 500 passos), com perda exatamente 0. Perda exatamente 0 é motivo para desconfiar.
- **Ativação:** sem ela, camadas lineares empilhadas valem por uma (produto de matrizes é matriz). `tanh` = S de −1 a 1; satura nas pontas. ReLU `max(0, x)`: grad 1 ou 0; não satura do lado positivo, mas pode morrer. `relu(x) + relu(−x) = |x|`.
- **`exp`:** regra local = a própria saída; vai servir no softmax.
- **Pesos aleatórios:** pesos iguais na mesma camada ficam iguais para sempre (simetria); o sorteio quebra isso.

Vídeo de apoio: a fase 2 corresponde ao 1º vídeo da série *Neural Networks: Zero to Hero* (Karpathy), "building micrograd".

## Convenções

- Cada fase em sua própria pasta (`fase1-neuronio/`, `fase2-autograd/`, ...).
- Para cada fase, manter um `NOTAS.md` com o que eu aprendi, as derivações e os bugs que me fizeram sofrer.
- Atualize os checkboxes deste arquivo quando eu concluir algo.