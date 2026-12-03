# Relatório — Atividade 03: grafos e localização de municípios

**Integrantes:** Maximilyano Gois Sena; José Augusto de Souza Costa; João Vitor Ribeiro Pacó.  
**Turma:** PET2037 - LABORATÓRIO DE ALGORITMOS E ESTRUTURA DE DADOS II - T01  
**Repositório:** https://github.com/maxgsena/atividade03-ibge-grafos
**Data das consultas:** 01/12/2026

## Método comum

As cidades foram tratadas como vértices. Calculamos as distâncias em quilômetros pela fórmula de Haversine, usando raio terrestre de 6371 km e convertendo latitude e longitude de graus para radianos. As coordenadas retornadas pelas malhas do IBGE representam o centro aproximado da caixa envolvente de cada município. Portanto, os pesos representam distância de grande círculo, não distância por rodovias.

## Questão 1 — Distância entre Pau dos Ferros e Mossoró

| Município | Código IBGE | Latitude | Longitude |
|---|---:|---:|---:|
| Pau dos Ferros | 2409407 | -6.102950 | -38.158300 |
| Mossoró | 2408003 | -5.185750 | -37.347100 |

**Distância calculada:** 135,86 km. É uma distância de grande círculo, não uma rota rodoviária.

## Questão 2 — Dez municípios mais próximos de Pau dos Ferros

| Posição | Município | Código IBGE | Distância |
|---:|---|---:|---:|
| 1 | Francisco Dantas | 2403905 | 9,38 km |
| 2 | São Francisco do Oeste | 2411908 | 12,58 km |
| 3 | Rafael Fernandes | 2410504 | 13,21 km |
| 4 | Encanto | 2403301 | 16,80 km |
| 5 | Portalegre | 2410207 | 17,13 km |
| 6 | Serrinha dos Pintos | 2413557 | 18,87 km |
| 7 | Ereré | 2304277 | 19,31 km |
| 8 | Marcelino Vieira | 2407302 | 19,84 km |
| 9 | Água Nova | 2400406 | 20,94 km |
| 10 | Taboleiro Grande | 2413805 | 22,96 km |

Pau dos Ferros foi excluído da lista. Foram considerados municípios do RN, PB e CE.

## Questão 3 — Municípios a até 100 km de Mossoró e Pau dos Ferros

| Município | Distância de Mossoró | Distância de Pau dos Ferros |
|---|---:|---:|
| Apodi | 75,67 km | 61,85 km |
| Campo Grande | 79,22 km | 96,03 km |
| Caraúbas | 70,67 km | 72,90 km |
| Felipe Guerra | 52,18 km | 83,70 km |
| Itaú | 94,38 km | 41,73 km |
| Janduís | 91,14 km | 76,38 km |
| Olho d'Água do Borges | 97,06 km | 51,31 km |
| Severiano Melo | 95,15 km | 41,94 km |

**Quantidade encontrada:** 8 municípios.

## Questão 5 — Existe rota? (BFS, limite de 20 km)

**Resultado:** não existe rota entre Pau dos Ferros e Natal quando cada aresta pode ter no máximo 20 km. As conexões nesse limite não ligam os dois vértices.

## Questão 6 — Menor rota (Dijkstra, limite de 30 km)

Dijkstra encontrou a seguinte rota geográfica entre Pau dos Ferros e João Pessoa:

| Trecho | Distância |
|---|---:|
| Pau dos Ferros → Antônio Martins | 29,05 km |
| Antônio Martins → Catolé do Rocha | 26,66 km |
| Catolé do Rocha → São Bento | 28,82 km |
| São Bento → Serra Negra do Norte | 19,25 km |
| Serra Negra do Norte → São João do Sabugi | 23,29 km |
| São João do Sabugi → Várzea | 17,51 km |
| Várzea → São José do Sabugi | 26,13 km |
| São José do Sabugi → Equador | 18,73 km |
| Equador → São Vicente do Seridó | 23,95 km |
| São Vicente do Seridó → Olivedos | 22,60 km |
| Olivedos → Pocinhos | 19,96 km |
| Pocinhos → Montadas | 17,46 km |
| Montadas → Matinhas | 19,11 km |
| Matinhas → Juarez Távora | 22,08 km |
| Juarez Távora → Gurinhém | 14,16 km |
| Gurinhém → Riachão do Poço | 16,47 km |
| Riachão do Poço → Cruz do Espírito Santo | 20,12 km |
| Cruz do Espírito Santo → João Pessoa | 25,69 km |

**Distância total:** 391,06 km. Todas as arestas da rota respeitam o limite de 30 km. Há conexões entre UFs quando atendem ao limite.

## Questão 7 — Município com mais vizinhos por estado

Para evitar milhares de consultas individuais, as coordenadas foram obtidas das malhas municipais oficiais do IBGE, consultadas por UF em qualidade mínima; calculamos o centro da caixa envolvente e aplicamos Haversine com limite de 15 km. A coordenada de Pau dos Ferros e Acari confere com os valores da atividade. A lista completa dos municípios empatados, códigos, graus e vizinhos de outra UF está em [resultado_7.txt](resultado_7.txt) (379 linhas, incluindo todos os empates). Uma localidade da listagem, Boa Esperança do Norte (5101837), ainda não tinha malha geográfica disponível; ficaram coordenadas calculadas para 5570 das 5571 localidades listadas.

## Questão 8 — Caixeiro viajante: municípios do RN iniciados por A ou B

A rota começa e termina em Acari e visita cada um dos 19 municípios uma vez. Foi usada uma heurística de vizinho mais próximo com múltiplas partidas e melhoria 2-opt. Ela encontra uma rota válida, mas não garante o ótimo global.

| Trecho | Distância |
|---|---:|
| Acari → Bodó | 56,67 km |
| Bodó → Barcelona | 56,22 km |
| Barcelona → Brejinho | 65,52 km |
| Brejinho → Baía Formosa | 43,86 km |
| Baía Formosa → Arez | 30,33 km |
| Arez → Bom Jesus | 47,92 km |
| Bom Jesus → Bento Fernandes | 42,94 km |
| Bento Fernandes → Angicos | 80,82 km |
| Angicos → Afonso Bezerra | 22,97 km |
| Afonso Bezerra → Alto do Rodrigues | 16,26 km |
| Alto do Rodrigues → Assú | 44,81 km |
| Assú → Areia Branca | 63,45 km |
| Areia Branca → Baraúna | 69,37 km |
| Baraúna → Apodi | 66,29 km |
| Apodi → Água Nova | 81,40 km |
| Água Nova → Alexandria | 40,48 km |
| Alexandria → Antônio Martins | 18,38 km |
| Antônio Martins → Almino Afonso | 19,93 km |
| Almino Afonso → Acari | 126,18 km |

**Distância total:** 993,81 km. O mapa interativo está em [rota_tsp.html](rota_tsp.html), com a sequência em [rota_tsp.csv](rota_tsp.csv). A linha mostra distâncias geográficas; uma rota no Google Maps usa estradas e terá outra distância.

## Questão 9 — Municípios da Paraíba e coordenadas geográficas

Foram listados os 223 municípios paraibanos, com código IBGE, nome, latitude e longitude. As coordenadas são os centros aproximados das caixas envolventes das malhas municipais do IBGE. A listagem completa está em [resultado_9.txt](resultado_9.txt).

## Questão 10 — Grafo entre Pau dos Ferros e municípios da Paraíba

O grafo contém somente Pau dos Ferros e os 223 municípios paraibanos. Cada par de vértices forma uma aresta não direcionada quando a distância Haversine é de até 50 km; o peso da aresta é essa distância. Dijkstra encontrou caminho de Pau dos Ferros para os 223 municípios da Paraíba. A distância acumulada até a cidade mais distante no caminho mínimo é 404,65 km, até Pitimbu. João Pessoa fica a 396,61 km pelo caminho mínimo neste grafo. A relação completa com o caminho mínimo até cada município está em [resultado_10.txt](resultado_10.txt).

## Arquivos de resultados

As saídas completas estão em `resultado_1.txt`, `resultado_2.txt`, `resultado_3.txt`, `resultado_5.txt`, `resultado_6.txt`, `resultado_7.txt`, `resultado_8.txt`, `resultado_9.txt` e `resultado_10.txt`. As questões 9 e 10 podem ser regeneradas com `python3 gerar_resultados_pb.py`, usando `coordenadas_municipios.csv`.

## Fontes de dados

- [API de localidades do IBGE](https://servicodados.ibge.gov.br/api/v1/localidades/municipios)
- [Malhas municipais do IBGE — malha por UF e divisões municipais](https://servicodados.ibge.gov.br/api/v3/malhas/estados/24?intrarregiao=municipio&formato=application%2Fvnd.geo%2Bjson&qualidade=minima)
- [Página do IBGE sobre a Malha Municipal](https://www.ibge.gov.br/geociencias/organizacao-do-territorio/malhas-territoriais/15774-malhas.html)
