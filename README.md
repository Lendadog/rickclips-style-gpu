# RickClips GPU

Skill para criar shorts verticais no Windows com personagens desenhados em 2D, cenários 3D e renderização híbrida em C++ e OpenCL. Esta é uma adaptação do **RickClips Style C++ de [LABS](https://github.com/paullabs)**. Veja a [licença](LICENSE) antes de compartilhar. A [licença da fonte Archivo Black](skills/rickclips-style-gpu/fontes/OFL-ArchivoBlack.txt) acompanha a fonte.

## Versão 2.0.0

O [modelo Niagara em movimento](skills/rickclips-style-gpu/modelos/niagara-v2/GUIA.md) demonstra a câmera Pico de 91 amostras, a suspensão independente dos eixos, a descarga da caçamba e a paralaxe da margem em 3D. O rio e a queda são procedurais. A biblioteca agora inclui materiais para oficina, pintura com sujeira, metais e rochas. O modelo estático continua disponível como `niagara`.

Use `previa720` para conferir os detalhes em 720 × 1280 com quatro amostras de base e oito adicionais nas bordas. O comando `final` mantém 1080 × 1920 a 30 fps. Cada modo usa um cache próprio.

## Instalação local

Copie a pasta [rickclips-style-gpu](skills/rickclips-style-gpu) para `%USERPROFILE%\.codex\skills\`. Se definiu `CODEX_HOME`, use a subpasta `skills` desse diretório. Abra uma nova sessão do Codex para a descoberta da skill.

Requer Windows x64, g++ com C++20 (WinLibs), FFmpeg e driver NVIDIA com OpenCL. A edição GPU tem seu próprio nome e cache. A versão clássica pode continuar instalada.

Em uma pasta de trabalho gravável, use o PowerShell para verificar o ambiente e iniciar um projeto de exemplo.

```powershell
$raiz = if ($env:CODEX_HOME) { $env:CODEX_HOME } else { Join-Path $env:USERPROFILE ".codex" }
$motor = Join-Path $raiz "skills/rickclips-style-gpu/historia.bat"
& $motor verificar
& $motor nova MeuShort
& $motor prova MeuShort A:20
& $motor comparar MeuShort A:20 3
& $motor nova Estudo --de niagara-v2
& $motor prova Estudo A:0,42,63,99,139 --limpo
& $motor previa720 Estudo --limpo
```

O comando de comparação salva PNGs, CSVs e uma página HTML com zoom sincronizado em `MeuShort\_obra-gpu\amostras`. O [guia da skill](skills/rickclips-style-gpu/SKILL.md) detalha a produção, da narração à exportação.

## O que a GPU faz

A placa calcula interseções dos raios de câmera, sombra solar, reflexo e rebatimento de luz, além da filtragem de ruído. A CPU gera a cena, resolve os materiais e os recortes transparentes, desenha os personagens, compõe o quadro e codifica o vídeo com libx264.

Em um teste com RTX 5060, 12 threads e um quadro de 1080 × 1920, a mediana de três rodadas foi de 7,44 s no modo CPU e 3,88 s no híbrido. A preparação da cena e a inicialização do OpenCL foram medidas separadamente. A diferença máxima foi de um nível por canal RGB de 8 bits. O ganho varia conforme o projeto.
