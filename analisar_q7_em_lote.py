#!/usr/bin/env python3
"""Batch equivalent of atividade03 7: IBGE minimum-quality municipal meshes per UF."""
import json, math, time, urllib.request

BASE = "https://servicodados.ibge.gov.br/api"
UFS = ["11","12","13","14","15","16","17","21","22","23","24","25","26","27","28","29","31","32","33","35","41","42","43","50","51","52","53"]
SIGLAS = {11:"RO",12:"AC",13:"AM",14:"RR",15:"PA",16:"AP",17:"TO",21:"MA",22:"PI",23:"CE",24:"RN",25:"PB",26:"PE",27:"AL",28:"SE",29:"BA",31:"MG",32:"ES",33:"RJ",35:"SP",41:"PR",42:"SC",43:"RS",50:"MS",51:"MT",52:"GO",53:"DF"}

def get_json(url):
    req = urllib.request.Request(url, headers={"User-Agent": "Atividade03ED2/1.0 (UFERSA coursework)"})
    with urllib.request.urlopen(req, timeout=45) as r:
        return json.load(r)

def coords_walk(value, out):
    if isinstance(value, list) and len(value) >= 2 and isinstance(value[0], (int, float)) and isinstance(value[1], (int, float)):
        out.append((value[0], value[1]))
    elif isinstance(value, list):
        for child in value:
            coords_walk(child, out)

def main():
    municipalities = get_json(BASE + "/v1/localidades/municipios")
    by_code = {str(m["id"]): {"code": int(m["id"]), "name": m["nome"], "uf": SIGLAS[int(m["id"]) // 100000]} for m in municipalities}
    print(f"Localidades recebidas: {len(by_code)}")
    for ufid in UFS:
        url = BASE + f"/v3/malhas/estados/{ufid}?intrarregiao=municipio&formato=application%2Fvnd.geo%2Bjson&qualidade=minima"
        geo = get_json(url)
        for feature in geo.get("features", []):
            code = str(feature.get("properties", {}).get("codarea", ""))
            if code not in by_code:
                continue
            xy = []
            coords_walk(feature.get("geometry", {}).get("coordinates", []), xy)
            if not xy:
                continue
            lons = [p[0] for p in xy]; lats = [p[1] for p in xy]
            by_code[code]["lon"] = (min(lons) + max(lons)) / 2
            by_code[code]["lat"] = (min(lats) + max(lats)) / 2
        print(f"UF {ufid}: malha consultada")
    rows = [v for v in by_code.values() if "lat" in v and "lon" in v]
    print(f"Coordenadas calculadas: {len(rows)}")
    # Spatial bins avoid comparing every pair across the entire country.
    cell = 0.10
    bins = {}
    for i, p in enumerate(rows):
        key = (math.floor(p["lat"] / cell), math.floor(p["lon"] / cell))
        bins.setdefault(key, []).append(i)
    deg = [0] * len(rows); foreign = [0] * len(rows)
    for i, a in enumerate(rows):
        by = math.floor(a["lat"] / cell); bx = math.floor(a["lon"] / cell)
        for dy in range(-2, 3):
            for dx in range(-2, 3):
                for j in bins.get((by + dy, bx + dx), []):
                    if j <= i: continue
                    b = rows[j]
                    p1, p2 = math.radians(a["lat"]), math.radians(b["lat"])
                    dp = p2-p1; dl = math.radians(b["lon"]-a["lon"])
                    h = math.sin(dp/2)**2 + math.cos(p1)*math.cos(p2)*math.sin(dl/2)**2
                    d = 6371 * 2 * math.atan2(math.sqrt(min(1,max(0,h))), math.sqrt(1-min(1,max(0,h))))
                    if d <= 15:
                        deg[i] += 1; deg[j] += 1
                        if a["uf"] != b["uf"]: foreign[i] += 1; foreign[j] += 1
    best = {}
    for i, p in enumerate(rows): best[p["uf"]] = max(best.get(p["uf"], 0), deg[i])
    out = open("resultado_7.txt", "w", encoding="utf-8")
    for i, p in enumerate(rows):
        if deg[i] == best[p["uf"]]:
            print(f"{p['uf']} {p['name']} {p['code']} grau={deg[i]} (outra UF={foreign[i]})", file=out)
    out.close()
    with open("coordenadas_municipios.csv", "w", encoding="utf-8") as f:
        f.write("codigo,nome,uf,latitude,longitude\n")
        for p in sorted(rows, key=lambda x:x["code"]):
            f.write(f"{p['code']},{json.dumps(p['name'],ensure_ascii=False)[1:-1]},{p['uf']},{p['lat']:.8f},{p['lon']:.8f}\n")
    print("Resultado salvo em resultado_7.txt; coordenadas em coordenadas_municipios.csv")

if __name__ == "__main__": main()
