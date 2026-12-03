# Atividade 03 — Grafos e municípios IBGE

Projeto em C com um comando por questão. O enunciado original pula a questão 4; foram acrescentadas as questões 9 e 10 para listar a Paraíba e analisar conexões com Pau dos Ferros.

## Compilar e executar (Linux)

Requisitos: GCC, Make, curl e acesso à internet. A biblioteca `libibge.so` usa a API pública do IBGE.

```sh
make
./atividade03 1   # Haversine entre Pau dos Ferros e Mossoró
./atividade03 2   # dez municípios mais próximos
./atividade03 3   # municípios dentro dos dois raios de 100 km
./atividade03 5   # BFS: Pau dos Ferros a Natal, arestas de até 20 km
./atividade03 6   # Dijkstra: Pau dos Ferros a João Pessoa, arestas de até 30 km
./atividade03 7   # maior grau por UF, limite de 15 km (consulta individual, pode demorar)
./atividade03 8   # TSP aproximado; grava rota_tsp.csv
./atividade03 9   # todos os municípios da Paraíba com coordenadas
./atividade03 10  # Dijkstra de Pau dos Ferros aos municípios da PB, arestas até 50 km
python3 gerar_resultados_pb.py # gera resultado_9.txt e resultado_10.txt com as coordenadas em lote
python3 gerar_mapa.py rota_tsp.csv
python3 -m http.server 8000
```

Para obter a questão 7 em tempo menor, execute `python3 analisar_q7_em_lote.py`. O auxiliar consulta a malha municipal do IBGE uma vez por UF (27 consultas) e calcula os centros das caixas envolventes e os graus do grafo. O resultado fica em `resultado_7.txt`; a lista de coordenadas é salva em `coordenadas_municipios.csv`.

Com o servidor local rodando, abra `http://localhost:8000/rota_tsp.html` no navegador. Não abra o HTML diretamente como `file://`: o servidor padrão do OpenStreetMap exige um `Referer` válido e pede que os clientes usem o endereço oficial de tiles. A política também exige atribuição visível, incluída no mapa.

As questões 2 e 3 pedem coordenadas dos municípios de três UFs/RN; 5 e 6 consultam todos os municípios das UFs envolvidas; 7 consulta o país inteiro. Essas consultas em lote podem demorar e dependem da API. A rotina informa o progresso no terminal.

A biblioteca retorna o centro aproximado da caixa envolvente do município. As distâncias são geográficas em grande círculo; não são distâncias por rodovia.

O script `gerar_resultados_pb.py` usa `coordenadas_municipios.csv`, produzido pelo auxiliar em lote da questão 7, para gerar as listas completas das questões 9 e 10. Assim, as saídas não dependem de uma chamada HTTP individual para cada município.

Na questão 10, o grafo contém Pau dos Ferros e todos os municípios paraibanos. Arestas não direcionadas são criadas entre qualquer par de vértices com distância Haversine de até 50 km; o peso da aresta é a distância calculada. Dijkstra mostra os municípios paraibanos alcançáveis e os caminhos de menor distância dentro desse conjunto de vértices.

## Algoritmos

- Haversine com raio terrestre de 6371 km.
- Q2 ordena pares município/distância.
- Q5 usa busca em largura (BFS).
- Q6 usa Dijkstra, com cálculo de arestas sob demanda e peso Haversine.
- Q7 conta graus e vizinhos de outra UF.
- Q8 usa vizinho mais próximo com múltiplos pontos iniciais e melhora 2-opt. É uma heurística e não prova o ótimo global.

## Arquivos

- `atividade03.c`: implementação.
- `ibge_api.h`, `libibge.so`: interface e biblioteca fornecidas na pasta original.
- `gerar_mapa.py`: cria um mapa HTML interativo a partir do CSV produzido pela questão 8.
- `RELATORIO.md`: modelo para registrar resultados reais e explicar os algoritmos.
