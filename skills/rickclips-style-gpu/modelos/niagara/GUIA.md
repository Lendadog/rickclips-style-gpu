# Caminhão basculante e cataratas

Exemplo de um quadro vertical em 1080 × 1920. Copie os arquivos de modelos/niagara para uma pasta de projeto antes de editar. Gere o quadro A:0 com o lançador da skill. Os arquivos de vídeo ou de imagem usados para comparar o resultado não são necessários.

## Reuso em outros planos

- Em automotivo.hpp, pedreira::estampado cria chapas com cantos arredondados na própria malha. Informe centro, dimensões e raio em metros, tinta e nó pai. Prefira essa opção para a silhueta do capô, teto, faróis e outras peças em close. Use caixas simples em partes internas.
- pedreira::esmalte diferencia a pintura da carroceria do metal cru. Use faixas de reflexão no mundo para delinear curvas sem desenhar reflexos por cima do objeto. Confira a exposição da grade e das bordas onde o sol incide.
- pedreira::roda recebe mundo, centro, raio, largura total, pai e a opção de poeira. O eixo é Y e a face externa aponta para -Y. Para expor o outro lado, gire o pai 180° ao redor de Z. A largura recomendada fica entre 60% e 100% do raio. A banda de rodagem, os furos escuros simulados por discos, as porcas e o cubo acompanham o pai.
- Em basculante.hpp, o conjunto se orienta para -X. O último argumento é o ângulo da caçamba em graus. A cena de exemplo usa 23,5°. Os pistões e as pedras na carga foram posicionados para este quadro. Recalcule as articulações e o deslocamento da carga para animar a descarga.
- Em motorista.hpp, o desenho do personagem, o letreiro da porta e as legendas são específicos do enquadramento de exemplo. Projete a janela do veículo na tela para reposicionar o ator em movimentos de câmera. Troque as inscrições antes de criar outro short.
- Em cataratas.hpp, rochas gera malhas com relevo e paisagem preenche o fundo por profundidade e recorta a espuma em primeiro plano. O limite de 24 metros, a linha de pedras e a queda são próprios da câmera do exemplo. A água é procedural em coordenadas de tela. Não use como simulação física ou como cenário 3D para uma órbita sem adaptar a projeção.

## Revisão

Compare o recorte do veículo em resolução nativa. Confira o ponto de apoio de cada pneu, os centros das porcas, o vão entre a caçamba e o chassi, a legibilidade do rosto e se o metal preserva detalhes nas áreas de brilho. Mantenha a amostragem final da skill.
