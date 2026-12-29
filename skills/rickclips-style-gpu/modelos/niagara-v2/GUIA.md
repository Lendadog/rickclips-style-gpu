# Niagara em movimento

O plano A tem 140 quadros a 30 fps, cerca de 4,67 s. A câmera sai do motorista, acompanha a descarga e abre para o paredão. O exemplo funciona sem vídeo externo. Não inclui áudio. As legendas do exemplo são desenhadas em historia.cpp. Ao adaptar, defina `legendaDoExemplo=false` antes de usar suas próprias legendas. A opção `--limpo` desliga apenas a montagem de som e legendas externas.

## Conferência

No PowerShell, em uma pasta de trabalho nova, use o caminho do lançador instalado.

```powershell
$motor = Join-Path $HOME '.codex/skills/rickclips-style-gpu/historia.bat'
& $motor nova Estudo --de niagara-v2
& $motor prova Estudo A:0,42,63,99,139 --limpo
& $motor previa720 Estudo --limpo
& $motor final Estudo --limpo
```

| Quadro | O que observar |
| --- | --- |
| 0 | O rosto acompanha a cabine. O reflexo não apaga a expressão. |
| 42 | Pneus em contato com o chão, folgas e escala de sujeira. |
| 63 | Pico de rotação. Observe a posição relativa das árvores e dos objetos próximos. |
| 99 | Pino da tampa, pistões e trajetória da carga. |
| 139 | Margem distante, rio contínuo, borda da queda e relevo das rochas. |

## Como transferir o movimento

Inclua `movimento.hpp` em qualquer projeto do motor. A função `movimento::pico(q, inicio, duracao)` devolve um progresso de 0 a 1. Início e duração são medidos em quadros. Ela interpola as 91 amostras do editor de curvas, equivalentes à curva aproximada `cubic-bezier(0.864, 0, 0.189, 1)`. A duração original é de 90 intervalos. A velocidade máxima fica perto de 52% do percurso temporal. Para outra duração, ajuste o terceiro argumento.

```cpp
double azimuteGraus = 21. - 40. * movimento::pico(q, 16, 90);
```

No exemplo, a órbita vai de +21° a −19° entre os quadros 16 e 106, com pico no 63. Depois retorna 14°. Em trajeto.hpp, caminho() calcula a distância, a lente e a mira separadamente. Defina os pontos de interesse em coordenadas do mundo. Evite aplicar a mesma curva simultaneamente a todos os parâmetros.

Para veículos, eixos() define o contato com o piso. base() aplica oscilação e impulsos de `movimento::mola(q - impacto)` à cabine e à carga em torno do apoio. Use a mesma transformação para projetar o ator e as inscrições. Ancore os pistões nas duas peças e recalcule o comprimento conforme a articulação. A carga desliza, cai sob gravidade e quica ao atingir o piso. Recalcule o piso e os instantes de soltura para outro cenário.

## Como transferir a aparência

- Use os cabeçalhos compartilhados do motor. Em desgaste.hpp, `desgaste::lataria("#E82214", 1.06f)` aplica sujeira à pintura. O segundo argumento controla a carga de resíduos. Ajuste o desgaste das ligas, do vidro e das tábuas separadamente. Posicione as faixas de reflexão no mundo. A poeira deve acompanhar a peça durante a órbita.
- Em mineral.hpp, `desgaste::rocha("#715A47")` cria estratos e fraturas. Combine com volumes de tamanhos diferentes e saliências que projetem sombra. Varie a silhueta antes de aumentar a frequência da textura.
- Em cataratas.hpp, margem() e penhasco() posicionam árvores e rochas em profundidade. paisagem() combina raios de câmera e profundidade. O rio se mantém no nível Z = −0,20 m até a borda em Y = −10,65 m. A partir dali começa a queda procedural. Reposicione esses limites ao adaptar o terreno e confira que a espuma respeita a oclusão. A água é uma aproximação visual.
- Para outro veículo, adapte a geometria de automotivo.hpp e basculante.hpp junto com os pontos de apoio em trajeto.hpp. Refaça as posições do motorista e das inscrições em historia.cpp. Confira os detalhes na resolução final.
