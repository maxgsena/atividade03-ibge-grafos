import csv, json, sys
from pathlib import Path

src = Path(sys.argv[1] if len(sys.argv) > 1 else 'rota_tsp.csv')
rows = list(csv.DictReader(src.open(encoding='utf-8')))
points = [{'name': r['nome'], 'code': int(r['codigo']), 'lat': float(r['latitude']), 'lon': float(r['longitude'])} for r in rows]
coords = [[p['lon'], p['lat']] for p in points]
center = [sum(p['lat'] for p in points[:-1]) / (len(points)-1), sum(p['lon'] for p in points[:-1]) / (len(points)-1)]
js = json.dumps(points, ensure_ascii=False)
out = src.with_name('rota_tsp.html')
out.write_text('''<!doctype html><html lang="pt-BR"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Rota TSP — municípios do RN</title><link rel="stylesheet" href="https://unpkg.com/leaflet@1.9.4/dist/leaflet.css"><style>body{font:16px system-ui;margin:0}header{padding:12px 18px}#map{height:86vh}</style><header><b>Rota aproximada — Haversine</b><br>Os pontos usam centros aproximados das caixas envolventes municipais. A linha não representa rodovias.</header><div id="map"></div><script src="https://unpkg.com/leaflet@1.9.4/dist/leaflet.js"></script><script>const pts=''' + js + ''', map=L.map('map').setView(''' + json.dumps(center) + ''',8);L.tileLayer('https://tile.openstreetmap.org/{z}/{x}/{y}.png',{attribution:'&copy; <a href="https://www.openstreetmap.org/copyright">OpenStreetMap contributors</a>'}).addTo(map);const line=[];pts.forEach((p,i)=>{const xy=[p.lat,p.lon];line.push(xy);L.marker(xy).addTo(map).bindPopup((i+1)+'. '+p.name+' (IBGE '+p.code+')');});L.polyline(line,{color:'#d22',weight:3}).addTo(map);map.fitBounds(line);</script></html>''', encoding='utf-8')
print(f'Mapa criado: {out.resolve()}')
