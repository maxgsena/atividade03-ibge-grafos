#define _POSIX_C_SOURCE 200809L
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ibge_api.h"
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define R_TERRA 6371.0
#define LIM 6000
typedef struct { Municipio m; } Cidade;
static Cidade *cidades;
static size_t n, cap;
static int selecionado(int modo,int codigo);

static int coletar(int codigo, const char *nome, void *ctx) {
    (void)ctx;
    if (n == cap) { size_t nc=cap?cap*2:256; Cidade *p=realloc(cidades,nc*sizeof(*p)); if(!p)return 0; cidades=p;cap=nc; }
    Municipio *m=&cidades[n].m; memset(m,0,sizeof(*m)); m->codigo=codigo;
    snprintf(m->nome,sizeof m->nome,"%s",nome); n++; return 1;
}
static int carregar(int modo) {
    IbgeStatus s=ibgeListarMunicipios(coletar,NULL);
    if(s!=IBGE_OK){fprintf(stderr,"Falha na listagem: %s\n",ibgeStatusMensagem(s));return 0;}
    if(modo==0)return 1;
    size_t alvo=0;for(size_t i=0;i<n;i++)if(selecionado(modo,cidades[i].m.codigo))alvo++;
    fprintf(stderr,"Consultando coordenadas de %zu municípios; isso pode demorar bastante.\n",alvo);
    size_t ok=0;
    size_t asked=0;for(size_t i=0;i<n;i++){if(!selecionado(modo,cidades[i].m.codigo)){cidades[i].m.latitude=NAN;cidades[i].m.longitude=NAN;continue;} Municipio tmp; s=ibgeBuscarMunicipio(cidades[i].m.codigo,&tmp); if(s==IBGE_OK){cidades[i].m=tmp;ok++;} else {cidades[i].m.latitude=NAN;cidades[i].m.longitude=NAN;} asked++; if(asked%100==0)fprintf(stderr,"%zu/%zu consultados\r",asked,alvo); }
    fprintf(stderr,"\nCoordenadas obtidas: %zu/%zu\n",ok,alvo); return 1;
}
static double rad(double x){return x*(M_PI/180.0);}
static double dist(const Municipio *a,const Municipio *b){
    double p1=rad(a->latitude),p2=rad(b->latitude),dp=p2-p1,dl=rad(b->longitude-a->longitude);
    double h=sin(dp/2)*sin(dp/2)+cos(p1)*cos(p2)*sin(dl/2)*sin(dl/2);
    if (h > 1) h = 1;
    if (h < 0) h = 0;
    return R_TERRA * 2 * atan2(sqrt(h), sqrt(1 - h));
}
static int buscar(int codigo,Municipio *m){IbgeStatus s=ibgeBuscarMunicipio(codigo,m);if(s!=IBGE_OK){fprintf(stderr,"IBGE %d: %s\n",codigo,ibgeStatusMensagem(s));return 0;}return 1;}
static int uf3(const Municipio*m){return !strcmp(m->uf,"RN")||!strcmp(m->uf,"CE")||!strcmp(m->uf,"PB");}
static int selecionado(int modo,int codigo){int uf=codigo/100000;return modo==1||(modo==2&&uf==24)||(modo==3&&(uf==23||uf==24||uf==25))||(modo==4&&uf==25)||(modo==5&&(uf==24||uf==25));}
static void ex1(void){Municipio a,b;if(!buscar(2409407,&a)||!buscar(2408003,&b))return;printf("%s (%d): %.6f, %.6f\n%s (%d): %.6f, %.6f\nDistância: %.2f km\nDistância de grande círculo; não representa trajeto rodoviário.\n",a.nome,a.codigo,a.latitude,a.longitude,b.nome,b.codigo,b.latitude,b.longitude,dist(&a,&b));}
typedef struct{Municipio m;double d;} Item;
static int cmpitem(const void*a,const void*b){double x=((Item*)a)->d,y=((Item*)b)->d;return (x>y)-(x<y);}
static void ex2(void){Municipio ref;if(!buscar(2409407,&ref)||!carregar(0))return;Item *v=malloc(n*sizeof(*v));size_t k=0;for(size_t i=0;i<n;i++)if(selecionado(3,cidades[i].m.codigo)&&cidades[i].m.codigo!=ref.codigo){Municipio m;if(ibgeBuscarMunicipio(cidades[i].m.codigo,&m)==IBGE_OK)v[k++]=(Item){m,dist(&ref,&m)};}qsort(v,k,sizeof(*v),cmpitem);for(size_t i=0;i<10&&i<k;i++)printf("%2zu. %-30s %d %.2f km\n",i+1,v[i].m.nome,v[i].m.codigo,v[i].d);free(v);}
static void ex3(void){Municipio moss,pf;if(!buscar(2408003,&moss)||!buscar(2409407,&pf)||!carregar(0))return;size_t count=0;for(size_t i=0;i<n;i++){Municipio m;if(cidades[i].m.codigo/100000!=24||ibgeBuscarMunicipio(cidades[i].m.codigo,&m)!=IBGE_OK)continue;double a=dist(&m,&moss),b=dist(&m,&pf);if(a<=100&&b<=100){printf("%-30s %.2f km de Mossoró; %.2f km de Pau dos Ferros\n",m.nome,a,b);count++;}}printf("Total: %zu municípios\n",count);}
static void ex5(void){
    if (!carregar(2)) return;
    size_t *ix = malloc(n * sizeof(*ix));
    size_t k = 0;
    for (size_t i = 0; i < n; i++)
        if (!strcmp(cidades[i].m.uf, "RN") && isfinite(cidades[i].m.latitude))
            ix[k++] = i;
    int s=-1,t=-1;for(size_t i=0;i<k;i++){if(cidades[ix[i]].m.codigo==2409407)s=(int)i;if(cidades[ix[i]].m.codigo==2408102)t=(int)i;}
    if(s<0||t<0){puts("Não foi possível localizar os vértices de origem/destino.");free(ix);return;}
    char *seen=calloc(k,1);int *prev=malloc(k*sizeof(int)),*q=malloc(k*sizeof(int));size_t h=0,z=0;for(size_t i=0;i<k;i++)prev[i]=-1;seen[s]=1;q[z++]=s;
    while(h<z){int u=q[h++];if(u==t)break;for(size_t v=0;v<k;v++)if(!seen[v]&&dist(&cidades[ix[u]].m,&cidades[ix[v]].m)<=20){seen[v]=1;prev[v]=u;q[z++]=(int)v;}}
    if (!seen[t]) {
        puts("Não existe rota com arestas de até 20 km.");
    } else {
        int *path = malloc(k * sizeof(int));
        size_t p = 0;
        for (int v = t; v != -1; v = prev[v]) path[p++] = v;
        printf("Rota (%zu municípios):\n", p);
        while (p > 0) {
            int city = path[--p];
            printf("%s%s", cidades[ix[city]].m.nome, p ? " -> " : "\n");
        }
        free(path);
    }
    free(seen); free(prev); free(q); free(ix);
}
static void ex6(void) {
    if (!carregar(3)) return;
    size_t *ix=malloc(n*sizeof(*ix)), k=0;
    for(size_t i=0;i<n;i++) if(uf3(&cidades[i].m)&&isfinite(cidades[i].m.latitude)) ix[k++]=i;
    int s=-1,t=-1;
    for(size_t i=0;i<k;i++){int c=cidades[ix[i]].m.codigo;if(c==2409407)s=(int)i;if(c==2507507)t=(int)i;}
    if(s<0||t<0){puts("Origem/destino indisponivel.");free(ix);return;}
    double *d=malloc(k*sizeof(*d)); int *prev=malloc(k*sizeof(*prev)); char *done=calloc(k,1);
    for(size_t i=0;i<k;i++){d[i]=INFINITY;prev[i]=-1;} d[s]=0;
    for(size_t z=0;z<k;z++){int u=-1;for(size_t i=0;i<k;i++)if(!done[i]&&(u<0||d[i]<d[u]))u=(int)i;if(u<0||!isfinite(d[u]))break;done[u]=1;if(u==t)break;for(size_t v=0;v<k;v++)if(!done[v]&&v!=(size_t)u){double w=dist(&cidades[ix[u]].m,&cidades[ix[v]].m);if(w<=30&&d[u]+w<d[v]){d[v]=d[u]+w;prev[v]=u;}}}
    if(!isfinite(d[t])) {
        double *need=malloc(k*sizeof(*need)); int *pmin=malloc(k*sizeof(*pmin)); memset(done,0,k);
        for(size_t i=0;i<k;i++){need[i]=INFINITY;pmin[i]=-1;} need[s]=0;
        for(size_t z=0;z<k;z++){int u=-1;for(size_t i=0;i<k;i++)if(!done[i]&&(u<0||need[i]<need[u]))u=(int)i;if(u<0||!isfinite(need[u]))break;done[u]=1;for(size_t v=0;v<k;v++)if(!done[v]&&v!=(size_t)u){double w=dist(&cidades[ix[u]].m,&cidades[ix[v]].m),cand=fmax(need[u],w);if(cand<need[v]){need[v]=cand;pmin[v]=u;}}}
        if(!isfinite(need[t])) puts("Nao existe caminho entre origem e destino nos dados consultados.");
        else {int *path=malloc(k*sizeof(*path));size_t z=0;for(int v=t;v!=-1;v=pmin[v])path[z++]=v;printf("Sem caminho com limite 30 km. Menor limite maximo por aresta que conecta origem/destino: %.2f km.\n",need[t]);printf("Caminho com esse limite: ");while(z){int v=path[--z];printf("%s%s",cidades[ix[v]].m.nome,z?" -> ":"\n");}free(path);}
        free(need);free(pmin);
    } else {
        int *path=malloc(k*sizeof(*path));size_t z=0;for(int v=t;v!=-1;v=prev[v])path[z++]=v;
        printf("Menor rota (%.2f km):\n",d[t]);
        while(z>1){int a=path[z-1],b=path[z-2];printf("%s -> %s: %.2f km\n",cidades[ix[a]].m.nome,cidades[ix[b]].m.nome,dist(&cidades[ix[a]].m,&cidades[ix[b]].m));z--;}
        printf("Total: %.2f km\n",d[t]);free(path);
    }
    free(ix);free(d);free(prev);free(done);
}
static void ex7(void){if(!carregar(1))return;size_t *deg=calloc(n,sizeof(size_t)),*fora=calloc(n,sizeof(size_t));for(size_t i=0;i<n;i++)if(isfinite(cidades[i].m.latitude))for(size_t j=i+1;j<n;j++)if(isfinite(cidades[j].m.latitude)&&dist(&cidades[i].m,&cidades[j].m)<=15){deg[i]++;deg[j]++;if(strcmp(cidades[i].m.uf,cidades[j].m.uf)){fora[i]++;fora[j]++;}}size_t best[27]={0};for(size_t i=0;i<n;i++){int u=-1;for(int j=0;j<27;j++)if(!strcmp(cidades[i].m.uf,(const char*[]){"AC","AL","AP","AM","BA","CE","DF","ES","GO","MA","MT","MS","MG","PA","PB","PR","PE","PI","RJ","RN","RS","RO","RR","SC","SP","SE","TO"}[j])){u=j;break;}if(u>=0&&deg[i]>best[u])best[u]=deg[i];}for(size_t i=0;i<n;i++)for(int j=0;j<27;j++)if(deg[i]==best[j]&&!strcmp(cidades[i].m.uf,(const char*[]){"AC","AL","AP","AM","BA","CE","DF","ES","GO","MA","MT","MS","MG","PA","PB","PR","PE","PI","RJ","RN","RS","RO","RR","SC","SP","SE","TO"}[j]))printf("%s %s %d grau=%zu (outra UF=%zu)\n",cidades[i].m.uf,cidades[i].m.nome,cidades[i].m.codigo,deg[i],fora[i]);free(deg);free(fora);}

typedef struct{int code;const char*nome;double lat,lon;} Ponto;
static Ponto pontos[]={{2400109,"Acari",-6.423950,-36.639350},{2400208,"Assú",-5.592250,-37.005600},{2400307,"Afonso Bezerra",-5.484150,-36.650150},{2400406,"Água Nova",-6.208850,-38.314950},{2400505,"Alexandria",-6.365650,-37.984400},{2400604,"Almino Afonso",-6.156850,-37.748900},{2400703,"Alto do Rodrigues",-5.342750,-36.687700},{2400802,"Angicos",-5.642400,-36.516700},{2400901,"Antônio Martins",-6.213250,-37.920050},{2401008,"Apodi",-5.628800,-37.865950},{2401107,"Areia Branca",-5.021650,-37.004300},{2401206,"Arez",-6.195250,-35.204450},{2401404,"Baía Formosa",-6.419300,-35.047900},{2401453,"Baraúna",-5.081900,-37.627650},{2401503,"Barcelona",-5.985350,-35.933300},{2401602,"Bento Fernandes",-5.670900,-35.786900},{2401651,"Bodó",-5.954100,-36.440700},{2401701,"Bom Jesus",-6.005900,-35.593800},{2401800,"Brejinho",-6.215850,-35.387900}};
static double pd(int a,int b){Municipio x={0},y={0};x.latitude=pontos[a].lat;x.longitude=pontos[a].lon;y.latitude=pontos[b].lat;y.longitude=pontos[b].lon;return dist(&x,&y);}
static void ex8(void){const int N=19;int best[19],cur[19];char used[19]={0};double bestd=INFINITY;/* Multi-start vizinho mais próximo seguido por 2-opt. */for(int st=0;st<N;st++){memset(used,0,sizeof used);cur[0]=st;used[st]=1;for(int p=1;p<N;p++){int u=cur[p-1],v=-1;double bd=INFINITY;for(int j=0;j<N;j++)if(!used[j]&&pd(u,j)<bd){bd=pd(u,j);v=j;}cur[p]=v;used[v]=1;}int changed=1;while(changed){changed=0;for(int i=1;i<N-1;i++)for(int j=i+1;j<N;j++){double old=pd(cur[i-1],cur[i])+pd(cur[j],cur[(j+1)%N]),nw=pd(cur[i-1],cur[j])+pd(cur[i],cur[(j+1)%N]);if(nw+1e-9<old){for(int a=i,b=j;a<b;a++,b--){int t=cur[a];cur[a]=cur[b];cur[b]=t;}changed=1;}}}double total=0;for(int i=0;i<N;i++)total+=pd(cur[i],cur[(i+1)%N]);if(total<bestd){bestd=total;memcpy(best,cur,sizeof best);}}int start=0;while(best[start]!=0)start++;int rotated[19];for(int i=0;i<N;i++)rotated[i]=best[(start+i)%N];memcpy(best,rotated,sizeof best);FILE*f=fopen("rota_tsp.csv","w");if(f)fprintf(f,"ordem,codigo,nome,latitude,longitude\n");puts("Rota aproximada (vizinho mais próximo + 2-opt; não garante ótimo global):");for(int i=0;i<N;i++){int a=best[i],b=best[(i+1)%N];printf("%s -> %s: %.2f km\n",pontos[a].nome,pontos[b].nome,pd(a,b));if(f)fprintf(f,"%d,%d,%s,%.6f,%.6f\n",i+1,pontos[a].code,pontos[a].nome,pontos[a].lat,pontos[a].lon);}printf("Total: %.2f km\n",bestd);if(f){fprintf(f,"%d,%d,%s,%.6f,%.6f\n",N+1,pontos[best[0]].code,pontos[best[0]].nome,pontos[best[0]].lat,pontos[best[0]].lon);fclose(f);puts("Dados do percurso salvos em rota_tsp.csv");}}
static void ex9(void){
    if(!carregar(4))return;
    size_t count=0;
    puts("Municípios da Paraíba (código, nome, latitude, longitude):");
    for(size_t i=0;i<n;i++)if(cidades[i].m.codigo/100000==25&&isfinite(cidades[i].m.latitude)){
        printf("%d, %s, %.6f, %.6f\n",cidades[i].m.codigo,cidades[i].m.nome,cidades[i].m.latitude,cidades[i].m.longitude);
        count++;
    }
    printf("Total: %zu municípios da Paraíba com coordenadas.\n",count);
}
static void ex10(void){
    Municipio pf;
    if(!buscar(2409407,&pf)||!carregar(4))return;
    size_t k=0;
    for(size_t i=0;i<n;i++)if(cidades[i].m.codigo/100000==25&&isfinite(cidades[i].m.latitude))k++;
    Municipio *vertices=malloc((k+1)*sizeof(*vertices));
    if(!vertices){fprintf(stderr,"Sem memória para criar o grafo.\n");return;}
    vertices[0]=pf;
    size_t pos=1;
    for(size_t i=0;i<n;i++)if(cidades[i].m.codigo/100000==25&&isfinite(cidades[i].m.latitude))vertices[pos++]=cidades[i].m;
    size_t nv=k+1;
    double *d=malloc(nv*sizeof(*d));
    int *prev=malloc(nv*sizeof(*prev));
    unsigned char *done=calloc(nv,1);
    if(!d||!prev||!done){fprintf(stderr,"Sem memória para processar o grafo.\n");free(vertices);free(d);free(prev);free(done);return;}
    for(size_t i=0;i<nv;i++){d[i]=INFINITY;prev[i]=-1;}
    d[0]=0;
    for(size_t it=0;it<nv;it++){
        int u=-1;
        for(size_t i=0;i<nv;i++)if(!done[i]&&(u<0||d[i]<d[u]))u=(int)i;
        if(u<0||!isfinite(d[u]))break;
        done[u]=1;
        for(size_t v=0;v<nv;v++)if(!done[v]&&v!=(size_t)u){
            double w=dist(&vertices[u],&vertices[v]);
            if(w<=50&&d[u]+w<d[v]){d[v]=d[u]+w;prev[v]=u;}
        }
    }
    printf("Grafo não direcionado: Pau dos Ferros + %zu municípios da Paraíba; arestas de até 50 km; peso Haversine.\n",k);
    size_t alcan=0;
    for(size_t v=1;v<nv;v++)if(isfinite(d[v])){
        int *path=malloc(nv*sizeof(*path));
        if(!path)continue;
        size_t len=0;for(int u=(int)v;u!=-1;u=prev[u])path[len++]=u;
        printf("%s (%d): %.2f km | ",vertices[v].nome,vertices[v].codigo,d[v]);
        while(len){int u=path[--len];printf("%s%s",vertices[u].nome,len?" -> ":"\n");}
        free(path);alcan++;
    }
    printf("Municípios paraibanos alcançáveis a partir de Pau dos Ferros: %zu de %zu.\n",alcan,k);
    free(vertices);free(d);free(prev);free(done);
}
int main(int argc,char**argv){if(argc!=2){fprintf(stderr,"Uso: %s <1|2|3|5|6|7|8|9|10>\n",argv[0]);return 2;}switch(atoi(argv[1])){case 1:ex1();break;case 2:ex2();break;case 3:ex3();break;case 5:ex5();break;case 6:ex6();break;case 7:ex7();break;case 8:ex8();break;case 9:ex9();break;case 10:ex10();break;default:fprintf(stderr,"Exercício inválido. O enunciado original não contém questão 4.\n");return 2;}free(cidades);return 0;}
