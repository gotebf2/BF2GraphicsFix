# BF2GraphicsFix

[English](README.md)

Corrige um bug do Battlefield 2 (1.50): depois de fazer logout e logar de novo, o gráfico cai para um preset inferior, como se tudo estivesse em Low, mesmo sem você mudar as opções de vídeo.

| Depois de logout e login (bug) | Gráfico normal |
| --- | --- |
| ![Pista sem faixas](images/runway-bug.jpg) | ![Pista com faixas](images/runway-normal.jpg) |
| ![Heliponto sem marcações](images/helipad-bug.jpg) | ![Heliponto com marcações](images/helipad-normal.jpg) |

## Como usar

1. Feche o jogo e o BF2Hub.
2. Baixe o `BF2GraphicsFix-2.1.zip` na página **Releases** deste repositório e extraia.
3. Coloque o `BF2GraphicsFix.exe` na pasta do Battlefield 2, ao lado do `BF2.exe`, e abra.
4. Clique em **Sim** e aceite o pedido de administrador, se aparecer.

Antes de alterar, o programa salva uma cópia chamada `BF2.exe.backup-graphicsfix`. Para desfazer, abra de novo e clique em **Sim**.

## Antes de jogar online

- A correção muda o hash do `BF2.exe`. Não se sabe como BF2Hub, PunkBuster ou servidores ranqueados reagem. Use por sua conta e risco.
- Se for reverter o patch do BF2Hub, desfaça esta correção antes.
- O programa não é assinado e altera outro programa, então o antivírus pode dar alerta. O código completo está em [`source`](source).

## Causa do bug

No login, o jogo primeiro envia ao renderizador um preset detectado automaticamente e depois carrega o seu `Video.con`. `VideoSettings::apply` compara essas opções com as últimas aplicadas, não com o que está no renderizador. No segundo login elas são iguais, então a função sai sem enviá-las e o renderizador fica no preset.

A correção remove essa saída antecipada:

| Endereço virtual | Posição no arquivo | Original | Corrigido |
| --- | --- | --- | --- |
| `4B281D` | `B1C1D` | `74 33` (`je`) | `90 90` (`nop nop`) |

O programa confere o código em volta antes e recusa qualquer arquivo diferente.

## Conteúdo

- [`source`](source): código-fonte. Compile com MinGW-w64 executando `build.sh`.
- [`openbf2`](openbf2): patch equivalente para o [OpenBF2](https://github.com/B2BF/OpenBF2), feito sobre o commit `9fe4d7c`. Ainda não testado no jogo.
- [`docs`](docs): relatório completo do bug em inglês e português.

SHA-256 do `BF2GraphicsFix.exe` 2.1: `86aa4171961438098d0ce93bd4fd6e678d296e46558793054aaa02fb4fcb97c1`

## Créditos

Os endereços vieram do código do projeto OpenBF2 e foram conferidos em um `BF2.exe` real. A análise e o código foram feitos com ajuda de IA (Claude).

Projeto não oficial, sem ligação com EA, DICE, BF2Hub ou OpenBF2. Nenhum arquivo do jogo está incluído.
