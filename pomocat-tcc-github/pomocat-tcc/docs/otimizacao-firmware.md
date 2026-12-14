# Otimizacao para particao de aplicativo de 3 MB

A imagem de logo original estava embutida como RGB565A8 em 1280x1280 (4.915.200 bytes de pixels), embora a tela seja 480x320 e o recurso fosse exibido com escala de 40%. Ela foi redimensionada para 480x480 e o fator de escala passou para 100%, preservando tamanho visual aproximado e reduzindo o payload da imagem para 691.200 bytes.

Foram removidas cópias duplicadas do diretório LVGL e arquivos de pacote CMSIS não necessários à compilação Arduino, mantendo a cópia lvgl-9.3.0 e as bibliotecas do projeto.

IMPORTANTE: esta otimização reduz fortemente o tamanho esperado, mas o tamanho final do firmware só é confirmado compilando no Arduino IDE com as mesmas versões de placa/bibliotecas. Antes de gravar, confirme que o esquema de partições selecionado é o correto.
