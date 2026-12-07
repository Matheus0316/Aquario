# Aquário 3D

## 1. O que o código faz

O projeto é uma aplicação acadêmica em C que cria um aquário tridimensional interativo usando OpenGL, GLU e FreeGLUT. O cenário contém um peixe controlado pelo usuário, dois peixes que nadam automaticamente, algas animadas, bolhas, pedras e porções de ração. A água tem uma textura animada e o fundo do aquário tem textura procedural de areia.

O usuário pode movimentar o peixe, soltar ração e tentar capturá-la. O programa contabiliza as porções capturadas e perdidas; a velocidade de queda aumenta conforme a pontuação. A câmera orbita o aquário e o holofote pode ser ligado ou desligado.

| Tecla | Ação |
| --- | --- |
| `↑` / `↓` | Avançar ou recuar com o peixe principal |
| `←` / `→` | Girar o peixe principal |
| `W` / `X` | Subir ou descer com o peixe principal |
| `Espaço` | Soltar ração no aquário |
| `L` | Ligar ou desligar o holofote |
| `A` / `D` | Girar a câmera ao redor do aquário |
| `R` / `F` | Aproximar ou afastar a câmera |
| `T` / `G` | Subir ou baixar a câmera |
| `Q` ou `Esc` | Encerrar o programa |

## 2. Imagem do programa

**Aquário com os holofotes ativos:**

![Aquário com os holofotes ativos](imagem/image.png)

**Aquário com os holofotes desligados:**

![Aquário com os holofotes desligados](imagem/image%20copy.png)

**Demonstração do programa:**

![GIF demonstrando o aquário](imagem/2026-12-07_00-34-37.gif)

## 3. Instruções de como compilar e executar (dependências, etc.)

### Dependências

- GCC e GNU Make.
- Bibliotecas e cabeçalhos de desenvolvimento do OpenGL, GLU e FreeGLUT.
- Ambiente gráfico com suporte a OpenGL.

O `Makefile` compila em C99 e vincula as bibliotecas `GL`, `GLU`, `glut` e `m`.

### Compilação e execução

Na raiz do repositório, compile e execute o programa com:

```sh
make
./aquario
```

Para compilar e iniciar em um único comando:

```sh
make run
```

Para remover o executável e os arquivos objeto gerados:

```sh
make clean
```

## 4. Principais problemas encontrados

- **Coordenar os módulos da cena:** os elementos são desenhados em arquivos separados e compartilham o estado do aquário. Foi necessário manter posições, limites e transformações consistentes entre eles.
- **Atualizar várias animações:** peixes, algas, bolhas, ração e água são atualizados pelo temporizador do FreeGLUT e precisam permanecer sincronizados com a renderização.
- **Gerar e aplicar texturas:** a água é recalculada durante a execução, enquanto a textura de areia é gerada uma vez. Cada textura precisa ser aplicada à superfície correta.
- **Integrar controles e atividade:** os comandos do teclado alteram o peixe, a câmera, o holofote e a ração; a detecção de captura precisa acompanhar a posição e a orientação do peixe.
- **Preservar os estados do OpenGL:** transformações, materiais, cores e opções de renderização de um objeto não devem interferir nos objetos desenhados em seguida.

## 5. O que pode ser melhorado (e como melhorar)

- **Movimento independente da taxa de quadros:** medir o tempo entre atualizações e usar esse intervalo para calcular deslocamentos e animações, mantendo velocidades semelhantes em computadores diferentes.
- **Nado dos peixes autônomos:** substituir as órbitas fixas por trajetórias com mudanças de direção e desvio de obstáculos.
- **Validação da lógica do jogo:** separar as regras de captura, queda e limites de movimento da renderização e criar testes automatizados para esses casos.
- **Facilidade de compilação em outros sistemas:** documentar as dependências por sistema operacional ou migrar o `Makefile` para uma ferramenta de build multiplataforma.

## 6. Os elementos de cada atividade prática

O Aquário 3D reúne conteúdos das seis aulas práticas listadas:

1. **OpenGL:** inicialização da janela e do loop de renderização com FreeGLUT; desenho do cenário e dos objetos com primitivas OpenGL.
2. **Visualização 3D:** transformações de translação, rotação e escala, projeção e câmera orbital para observar o aquário.
3. **Algoritmos de Visibilidade:** uso do buffer de profundidade (`GL_DEPTH_TEST`) para exibir corretamente objetos próximos e distantes na cena.
4. **Iluminação e Sombreamento:** luzes ambiente, difusa e especular, materiais dos objetos e holofote controlável.
5. **Textura:** textura procedural de areia e textura animada de água aplicadas às superfícies do aquário.
6. **Curvas Paramétricas:** curvas cúbicas de Bézier usadas para desenhar e animar as algas.

## 7. O que cada integrante fez

- **Matheus:** implementou os dois peixes menores de nado autônomo, a progressão da velocidade de queda da ração e a animação das bolhas. Também criou a textura procedural de areia para o chão, complementou os comentários nos trechos do código que ainda precisavam de documentação e elaborou este README.
- **Mikael:** desenvolveu os demais componentes do projeto, incluindo a estrutura principal da aplicação, o aquário tridimensional, o peixe controlável, a câmera, a iluminação, as texturas originais, as algas, o HUD e a lógica de interação.
