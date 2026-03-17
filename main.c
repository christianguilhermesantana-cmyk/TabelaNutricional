#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <commdlg.h>

#define ID_GERAR 1
#define ID_LIMPAR 2
#define ID_VISUALIZAR 3
#define ID_SALVAR 4

HWND porcoes, calorias, carbo, proteinas, gorduras, sodio, ingredientes;

char arquivoSalvo[260] = "tabela_nutricional.html";

void limparCampos(){

SetWindowText(porcoes,"");
SetWindowText(calorias,"");
SetWindowText(carbo,"");
SetWindowText(proteinas,"");
SetWindowText(gorduras,"");
SetWindowText(sodio,"");
SetWindowText(ingredientes,"");

}

int camposObrigatorios(){

char p[50], c[50], carb[50];

GetWindowText(porcoes,p,50);
GetWindowText(calorias,c,50);
GetWindowText(carbo,carb,50);

if(strlen(p)==0 || strlen(c)==0 || strlen(carb)==0)
return 0;

return 1;

}

void escreverTabela(FILE *f){

char p[50], cal[50], carb[50], pr[50], go[50], so[50], ing[500];

GetWindowText(porcoes,p,50);
GetWindowText(calorias,cal,50);
GetWindowText(carbo,carb,50);
GetWindowText(proteinas,pr,50);
GetWindowText(gorduras,go,50);
GetWindowText(sodio,so,50);
GetWindowText(ingredientes,ing,500);

fprintf(f,"<html><meta charset='UTF-8'><body style='font-family:Arial'>");

fprintf(f,"<h4>INFORMACAO NUTRICIONAL</h4>");

fprintf(f,"<table border='1' cellspacing='0' cellpadding='5'>");

fprintf(f,"<tr><td>Porcoes por embalagem</td><td>%s</td></tr>",p);
fprintf(f,"<tr><td>Calorias (kcal)</td><td>%s</td></tr>",cal);
fprintf(f,"<tr><td>Carboidratos (g)</td><td>%s</td></tr>",carb);

if(strlen(pr)>0)
fprintf(f,"<tr><td>Proteinas (g)</td><td>%s</td></tr>",pr);

if(strlen(go)>0)
fprintf(f,"<tr><td>Gorduras totais (g)</td><td>%s</td></tr>",go);

if(strlen(so)>0)
fprintf(f,"<tr><td>Sodio (mg)</td><td>%s</td></tr>",so);

fprintf(f,"</table>");

if(strlen(ing)>0){

fprintf(f,"<h4>Ingredientes</h4>");
fprintf(f,"<p>%s</p>",ing);

}

fprintf(f,"</body></html>");

}

void gerarTabela(){

if(!camposObrigatorios()){

MessageBox(NULL,
"Preencha os campos obrigatorios:\nPorcoes, Calorias e Carboidratos",
"Erro",
MB_ICONERROR);

return;

}

FILE *f = fopen(arquivoSalvo,"w");

if(!f){
MessageBox(NULL,"Erro ao criar arquivo","Erro",MB_ICONERROR);
return;
}

escreverTabela(f);

fclose(f);

MessageBox(NULL,"Tabela gerada com sucesso!","Sucesso",MB_OK);

}

void salvarComo(){

OPENFILENAME ofn;

ZeroMemory(&ofn,sizeof(ofn));

ofn.lStructSize = sizeof(ofn);
ofn.lpstrFile = arquivoSalvo;
ofn.nMaxFile = sizeof(arquivoSalvo);
ofn.lpstrFilter = "HTML Files (*.html)\0*.html\0";
ofn.Flags = OFN_PATHMUSTEXIST | OFN_EXPLORER;
ofn.lpstrDefExt = "html";

GetSaveFileName(&ofn);

}

void visualizar(){

ShellExecute(NULL,"open",arquivoSalvo,NULL,NULL,SW_SHOW);

}

LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp){

switch(msg){

case WM_CREATE:

CreateWindow("STATIC","Porcoes por embalagem *",
WS_VISIBLE|WS_CHILD,
20,20,180,20,
hwnd,NULL,NULL,NULL);

porcoes = CreateWindow("EDIT","",
WS_VISIBLE|WS_CHILD|WS_BORDER,
200,20,150,20,
hwnd,NULL,NULL,NULL);


CreateWindow("STATIC","Calorias (kcal) *",
WS_VISIBLE|WS_CHILD,
20,50,180,20,
hwnd,NULL,NULL,NULL);

calorias = CreateWindow("EDIT","",
WS_VISIBLE|WS_CHILD|WS_BORDER,
200,50,150,20,
hwnd,NULL,NULL,NULL);


CreateWindow("STATIC","Carboidratos (g) *",
WS_VISIBLE|WS_CHILD,
20,80,180,20,
hwnd,NULL,NULL,NULL);

carbo = CreateWindow("EDIT","",
WS_VISIBLE|WS_CHILD|WS_BORDER,
200,80,150,20,
hwnd,NULL,NULL,NULL);


CreateWindow("STATIC","Proteinas (g)",
WS_VISIBLE|WS_CHILD,
20,110,180,20,
hwnd,NULL,NULL,NULL);

proteinas = CreateWindow("EDIT","",
WS_VISIBLE|WS_CHILD|WS_BORDER,
200,110,150,20,
hwnd,NULL,NULL,NULL);


CreateWindow("STATIC","Gorduras totais (g)",
WS_VISIBLE|WS_CHILD,
20,140,180,20,
hwnd,NULL,NULL,NULL);

gorduras = CreateWindow("EDIT","",
WS_VISIBLE|WS_CHILD|WS_BORDER,
200,140,150,20,
hwnd,NULL,NULL,NULL);


CreateWindow("STATIC","Sodio (mg)",
WS_VISIBLE|WS_CHILD,
20,170,180,20,
hwnd,NULL,NULL,NULL);

sodio = CreateWindow("EDIT","",
WS_VISIBLE|WS_CHILD|WS_BORDER,
200,170,150,20,
hwnd,NULL,NULL,NULL);


CreateWindow("STATIC","Ingredientes",
WS_VISIBLE|WS_CHILD,
20,200,180,20,
hwnd,NULL,NULL,NULL);

ingredientes = CreateWindow("EDIT","",
WS_VISIBLE|WS_CHILD|WS_BORDER,
200,200,150,60,
hwnd,NULL,NULL,NULL);


CreateWindow("BUTTON","Salvar como",
WS_VISIBLE|WS_CHILD,
30,300,90,30,
hwnd,(HMENU)ID_SALVAR,NULL,NULL);

CreateWindow("BUTTON","Gerar",
WS_VISIBLE|WS_CHILD,
130,300,80,30,
hwnd,(HMENU)ID_GERAR,NULL,NULL);

CreateWindow("BUTTON","Limpar",
WS_VISIBLE|WS_CHILD,
220,300,80,30,
hwnd,(HMENU)ID_LIMPAR,NULL,NULL);

CreateWindow("BUTTON","Visualizar",
WS_VISIBLE|WS_CHILD,
310,300,90,30,
hwnd,(HMENU)ID_VISUALIZAR,NULL,NULL);

break;

case WM_COMMAND:

if(LOWORD(wp)==ID_GERAR) gerarTabela();
if(LOWORD(wp)==ID_LIMPAR) limparCampos();
if(LOWORD(wp)==ID_VISUALIZAR) visualizar();
if(LOWORD(wp)==ID_SALVAR) salvarComo();

break;

case WM_DESTROY:
PostQuitMessage(0);
break;

default:
return DefWindowProc(hwnd,msg,wp,lp);

}

return 0;

}

int WINAPI WinMain(HINSTANCE hInst,HINSTANCE hPrev,LPSTR args,int ncmd){

WNDCLASS wc={0};

wc.lpszClassName="nutriapp";
wc.hInstance=hInst;
wc.lpfnWndProc=WindowProcedure;

RegisterClass(&wc);

CreateWindow(
"nutriapp",
"Gerador de tabela nutricional",
WS_OVERLAPPEDWINDOW|WS_VISIBLE,
100,100,430,380,
NULL,NULL,hInst,NULL);

MSG msg;

while(GetMessage(&msg,NULL,0,0)){

TranslateMessage(&msg);
DispatchMessage(&msg);

}

return 0;

}
