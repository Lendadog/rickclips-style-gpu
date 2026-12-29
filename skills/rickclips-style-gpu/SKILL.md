---
name: rickclips-style-gpu
description: Cria e renderiza shorts animados com personagens 2D em cenários 3D, câmera dinâmica e materiais procedurais em C++ e OpenCL no Windows x64. Use por padrão para novos shorts, cenas RickClips, render com a RTX 5060 ou comparação de CPU e GPU. Para a edição clássica somente CPU use rickclips-style-cpp.
metadata:
  version: "2.0.0"
---

# RickClips com GPU

Use `historia.bat` nesta pasta. No PowerShell, invoque com `& "$SkillDir/historia.bat" ...`. Use caminhos absolutos para a pasta do projeto e a saída. Execute em uma pasta de trabalho com permissão de escrita. O teste cria `_obra-gpu` na pasta atual. O projeto fica fora da pasta da skill. Os comandos também funcionam com a estrutura dividida de Correio (motor.cpp, historia.cpp e musica.cpp). Não use o fazer.ps1 de um projeto antigo para acionar esta edição.

## Desenho e roteiro

Leia [PADRAO](referencias/PADRAO.md) e [PECAS](referencias/PECAS.md) antes de desenhar. Para histórias novas, siga [ROTEIRO](referencias/ROTEIRO.md). Crie personagens e composições originais. Mantenha os personagens desenhados em 2D no cenário 3D. Preserve traço, luz, legenda, fonte e movimentos de câmera salvo pedido do usuário. Guarde as fontes de datas, fatos e números no projeto. Identifique dramatizações.

Em planos próximos, confira a referência a 100% e use os [materiais e ferragens de oficina](referencias/PECAS.md#oficina) quando couberem. Observe onde as peças se prendem, espessura, juntas, resposta à luz e detalhe de fundo. Modele no mundo 3D as peças que mudam de perspectiva. Confira a oclusão nos pontos de contato com as mãos. Evite desenhar por cima de ferragens existentes ou fixar o brilho na tela.

## Produção

1. Execute `historia.bat verificar` para testar g++, FFmpeg e a compilação dos kernels OpenCL. Em caso de falta de componentes, informe o que falta e peça autorização antes de instalar. Não é necessário instalar o CUDA Toolkit. Se o usuário pediu GPU, não substitua o teste por CPU sem avisar.
2. Para um novo curta, proponha e aprove o roteiro com o usuário. Use `historia.bat nova PASTA` ou acrescente `--de otis` ou `--de emus`. Uma frase por linha em roteiro.tsv. Se o usuário já entregou roteiro ou narração aprovados, aproveite-os.
3. Use `historia.bat voz PASTA GRAVACAO` com a voz escolhida e aprovada. Atualize NQ em plano.hpp. O alinhamento substitui as entradas de som/legendas.tsv. Preserve edições anteriores antes de refazer esse passo. Monte câmera e emendas em plano.hpp, ambiente em lugares.hpp, gestos e olhar em personagens.hpp e sons em som.hpp.
4. Faça `historia.bat prova PASTA A:20,60 B:150` com os quadros importantes e o centro de cada transição. Abra prova-gpu.jpg e revise. O olhar precede a cabeça. Confira interação das mãos, pés, foco, silhueta, espaço para legenda e letreiros. Mantenha a câmera em movimento e use objetos junto à lente nas passagens. Mostre a prova e aguarde aprovação.
5. Execute `medir PASTA`, `som PASTA` e `rascunho PASTA` pelo mesmo lançador. Verifique cortes, áudio e legendas em folhas de quadros. Apresente a prévia e aguarde aprovação para o final, salvo autorização já recebida.
6. Use `historia.bat final PASTA --saida CAMINHO.mp4`. O padrão é 1080 × 1920 a 30 fps. Rode em segundo plano e acompanhe. Repita o comando para retomar. Com `--so B`, apenas o cache da cena B é invalidado intencionalmente. Verifique resolução e duração com ffprobe, decodifique o MP4 e confira a sincronização. A montagem usa o áudio de som/mix.wav. Se estiver ausente, o arquivo sairá sem som.

## Comparar ou renderizar uma imagem

- `historia.bat quadro PASTA A:54 --saida CAMINHO.png` renderiza um quadro da cena, antes da montagem de legendas, transições e grão final. `--cpu` seleciona o caminho clássico explicitamente.
- `historia.bat comparar PASTA A:54 3 --saida DIRETORIO` alterna a ordem CPU e GPU em três rodadas. Use o mesmo projeto, quadro e amostragem. Para medições evite outros renders ao mesmo tempo. O diretório de saída recebe os PNGs, CSVs e um HTML local com as imagens, medianas e zoom sincronizado. Sem `--saida`, procure em `PASTA/_obra-gpu/amostras`. Abra o comparativo quando pedido. Relate separadamente a montagem da cena e a inicialização da GPU. O tempo de gravação dos arquivos fica fora da medição. Não extrapole um quadro para o curta inteiro.

## Execução

Os kernels de cpp/luz.cl calculam interseções de câmera, sombra solar, reflexos, luz indireta e filtragem do ruído. A CPU prepara os raios, resolve materiais, máscaras transparentes, luzes locais, ilustrações e composição. O motor preserva o encoder libx264. O modo padrão exige uma GPU NVIDIA com OpenCL e prioriza o nome 5060. O programa informa a placa detectada. Não reporte uso de núcleos RT dedicados.

O lançador compila em PASTA/_obra-gpu e separa o cache pelo dispositivo e amostragem. O padrão final usa quatro amostras de base e oito adicionais nas bordas. Não reduza esses valores para obter vantagem no comparativo. Se a memória da placa for insuficiente, reduza a concorrência com `$env:NUCLEOS='6'` e repita. Para diagnosticar problemas use `--cpu`. O modo CPU não inicializa o OpenCL.

## Câmera, materiais e profundidade

Antes de planejar o movimento de um novo short, consulte o [guia da cena animada](modelos/niagara-v2/GUIA.md). Identifique o que precisa ficar legível em cada instante. Use a curva Pico de movimento.hpp em mudanças rápidas de foco narrativo e confira o quadro de maior velocidade. Mantenha a paralaxe coerente entre objetos próximos, médios e distantes. Separe a vibração mecânica do movimento da câmera. Teste reflexos, desgaste e contato com o chão em close e no plano aberto. Adapte a intensidade, o ritmo e os materiais à história.

Use `historia.bat previa720 PASTA` para avaliar texturas e movimentos a 720 × 1280 com a amostragem de 4 + 8 do final. O cache é separado do rascunho e do Full HD. Use `nova PASTA --de niagara-v2` para estudar o plano de 140 quadros ou adaptar o caminhão e a paisagem em movimento. Para histórias independentes, parta do modelo simples e reutilize as peças pertinentes, sem importar o texto nem a composição do exemplo.

## Quadro de estudo original

Para caminhões, rodas detalhadas, pintura automotiva ou quedas de água, consulte [o guia e as peças do modelo Niagara](modelos/niagara/GUIA.md). Use o comando **nova PROJETO --de niagara** para iniciar uma cópia do quadro de estudo A:0. Para outros projetos, copie apenas os componentes necessários. Reposicione motorista, inscrições e máscaras da paisagem de acordo com a câmera de cada cena.

## Créditos

Adaptação do RickClips Style C++ de [LABS](https://github.com/paullabs). Preserve o [aviso de licença](LICENSE) e a [licença da fonte Archivo Black](fontes/OFL-ArchivoBlack.txt) ao compartilhar esta versão.
