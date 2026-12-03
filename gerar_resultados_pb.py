#!/usr/bin/env python3
"""Gera resultados completos das questões 9 e 10 a partir da malha IBGE em CSV."""
import csv
import heapq
import math


def haversine(a, b):
    lat1, lon1 = math.radians(float(a["latitude"])), math.radians(float(a["longitude"]))
    lat2, lon2 = math.radians(float(b["latitude"])), math.radians(float(b["longitude"]))
    dp, dl = lat2 - lat1, lon2 - lon1
    h = math.sin(dp / 2) ** 2 + math.cos(lat1) * math.cos(lat2) * math.sin(dl / 2) ** 2
    return 6371 * 2 * math.atan2(math.sqrt(min(1, max(0, h))), math.sqrt(1 - min(1, max(0, h))))


with open("coordenadas_municipios.csv", encoding="utf-8", newline="") as f:
    rows = list(csv.DictReader(f))
pb = sorted((r for r in rows if r["uf"] == "PB"), key=lambda r: int(r["codigo"]))
assert len(pb) == 223, f"Esperava 223 municípios da PB, encontrei {len(pb)}"
pf = next(r for r in rows if r["codigo"] == "2409407")

with open("resultado_9.txt", "w", encoding="utf-8") as f:
    print("Municípios da Paraíba (código, nome, latitude, longitude):", file=f)
    for r in pb:
        print(f'{r["codigo"]}, {r["nome"]}, {float(r["latitude"]):.6f}, {float(r["longitude"]):.6f}', file=f)
    print(f"Total: {len(pb)} municípios da Paraíba com coordenadas.", file=f)

vertices = [pf] + pb
n = len(vertices)
dist = [math.inf] * n
prev = [-1] * n
dist[0] = 0.0
heap = [(0.0, 0)]
while heap:
    du, u = heapq.heappop(heap)
    if du != dist[u]:
        continue
    for v in range(n):
        if v == u:
            continue
        w = haversine(vertices[u], vertices[v])
        if w <= 50 and du + w < dist[v]:
            dist[v], prev[v] = du + w, u
            heapq.heappush(heap, (dist[v], v))

with open("resultado_10.txt", "w", encoding="utf-8") as f:
    print(f"Grafo não direcionado: Pau dos Ferros + {len(pb)} municípios da Paraíba; arestas de até 50 km; peso Haversine.", file=f)
    reachable = 0
    for v in range(1, n):
        if not math.isfinite(dist[v]):
            continue
        reachable += 1
        path, u = [], v
        while u != -1:
            path.append(vertices[u]["nome"])
            u = prev[u]
        print(f'{vertices[v]["nome"]} ({vertices[v]["codigo"]}): {dist[v]:.2f} km | ' + " -> ".join(reversed(path)), file=f)
    print(f"Municípios paraibanos alcançáveis a partir de Pau dos Ferros: {reachable} de {len(pb)}.", file=f)
print(f"Questão 9: {len(pb)} municípios; questão 10: {reachable} alcançáveis.")
