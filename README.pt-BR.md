# BF2GraphicsFix

[English](README.md)

Corrige um bug do Battlefield 2 (1.50): depois de fazer logout e logar de novo, o gráfico cai para um preset inferior, como se tudo estivesse em Low, mesmo sem você mudar as opções de vídeo.

| Depois de logout e login (bug) | Gráfico normal |
| --- | --- |
| ![Pista sem faixas](images/runway-bug.jpg) | ![Pista com faixas](images/runway-normal.jpg) |
| ![Heliponto sem marcações](images/helipad-bug.jpg) | ![Heliponto com marcações](images/helipad-normal.jpg) |

## Como usar

1. Feche o jogo e o BF2Hub.
2. Se você usou a versão 2.1 desta correção, abra o `BF2GraphicsFix.exe` de novo e clique em **Sim** para desfazer.
3. Baixe o `BF2GraphicsFix-3.0.zip` na página **Releases** deste repositório e extraia.
4. Copie a `dinput8.dll` para a pasta do Battlefield 2, ao lado do `BF2.exe`. Se já existir uma `dinput8.dll` ali, pare: ela é de outro mod e não deve ser substituída.
5. Abra o jogo como sempre.

Para remover a correção, apague essa `dinput8.dll` da pasta do jogo.

O próprio jogo carrega a DLL. Ela corrige só na memória, então não abre janela e o `BF2.exe` não é alterado. As chamadas do DirectInput são repassadas à `dinput8.dll` original do Windows.

## Antes de jogar online

- Um anti-cheat pode estranhar uma DLL que altera o jogo na memória. Não se sabe como PunkBuster ou servidores ranqueados reagem. Use por sua conta e risco.
- A DLL não é assinada, então o antivírus pode dar alerta. O código completo está em [`source-dll`](source-dll).

### Sobre a versão 2.1

A versão 2.1 grava a correção de forma permanente no `BF2.exe`. Com isso, o BF2Hub Client mostra "Unknown file version" e não inicia o jogo, embora abrir o `BF2.exe` direto continue funcionando. A versão 3.0 é a recomendada.

## Causa do bug

No login, o jogo primeiro envia ao renderizador um preset detectado automaticamente e depois carrega o seu `Video.con`. `VideoSettings::apply` compara essas opções com as últimas aplicadas, não com o que está no renderizador. No segundo login elas são iguais, então a função sai sem enviá-las e o renderizador fica no preset.

A correção remove essa saída antecipada:

| Endereço virtual | Posição no arquivo | Original | Corrigido |
| --- | --- | --- | --- |
| `4B281D` | `B1C1D` | `74 33` (`je`) | `90 90` (`nop nop`) |

As duas versões conferem o código em volta antes e não mudam nada se ele for diferente.

## Conteúdo

- [`source-dll`](source-dll): código-fonte da versão 3.0 (`dinput8.dll`). Compile com MinGW-w64 executando `build.sh`.
- [`source`](source): código-fonte da versão 2.1 (correção permanente).
- [`openbf2`](openbf2): patch equivalente para o [OpenBF2](https://github.com/B2BF/OpenBF2), feito sobre o commit `9fe4d7c`. Ainda não testado no jogo.
- [`docs`](docs): relatório completo do bug em inglês e português.

SHA-256 da `dinput8.dll` 3.0: `d40f0697e1a263c98d290c3b57f7ac194b0f9e1fe5856beccb90f0500a9eafd7`

## Créditos

Os endereços vieram do código do projeto OpenBF2 e foram conferidos em um `BF2.exe` real. A análise e o código foram feitos com ajuda de IA (Claude).

Projeto não oficial, sem ligação com EA, DICE, BF2Hub ou OpenBF2. Nenhum arquivo do jogo está incluído.
