#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "memoryContext.h"
#include "Utility.h"

int validDate(const char *value)
{
  static const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  int year, month, day;

  if (value == NULL || strlen(value) != 10 || value[4] != '-' || value[7] != '-')
    return 0;

  for (int i = 0; i < 10; i++)
    if (i != 4 && i != 7 && !isdigit((unsigned char)value[i]))
      return 0;

  year = (value[0] - '0') * 1000 + (value[1] - '0') * 100 +
         (value[2] - '0') * 10 + (value[3] - '0');
  month = (value[5] - '0') * 10 + (value[6] - '0');
  day = (value[8] - '0') * 10 + (value[9] - '0');

  if (year < 1 || month < 1 || month > 12)
    return 0;

  int maxDay = daysInMonth[month - 1];
  if (month == 2 && (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0)))
    maxDay = 29;

  return day >= 1 && day <= maxDay;
}

Nodo *novoNodo(void *inf){
  Nodo *novo = uffslloc(sizeof(Nodo));
  novo->inf = inf;
  novo->ant = novo->prox = NULL;
  return novo;
}

Lista *novaLista(int (*cmp)(void *inf1,void *inf2)){
  Lista *l = uffslloc(sizeof(Lista));
  if(!l){
    printf("Impossivel alocar lista!\n");
    return NULL;
  }
  l->tam = 0;
  l->cmp = cmp;
  l->prim = l->ult = NULL;
  return l;
}

void adcNodo(Lista *l,Nodo *i,void *inf){
  Nodo *novo = novoNodo(inf);
  if(i){
    if(i == l->ult){
      novo->ant = l->ult;
      l->ult->prox = novo;
      l->ult = novo;
    }
    else{
      novo->ant = i;
      novo->prox = i->prox;
      novo->prox->ant = novo;
      i->prox = novo;
    }
  }
  else if(l->prim){
    novo->prox = l->prim;
    if(l->prim) l->prim->ant = novo;
    l->prim = novo;
  }
  else l->prim = l->ult = novo;
  l->tam++;
}

void *rmvNodoPtr(Lista *l,Nodo *i){
  if(i == l->prim){
    l->prim = i->prox;
    if(l->prim) l->prim->ant = NULL;
  }
  else if(i == l->ult){
    l->ult = i->ant;
    if(l->ult) l->ult->prox = NULL;
  }
  else{
    i->ant->prox = i->prox;
    i->prox->ant = i->ant;
  }
  void *rinf = i->inf;
  i = NULL;
  l->tam--;
  return rinf;
}

Nodo *busca(Lista *l,void *inf){
  Nodo *i;
  for(i = l->prim; i; i = i->prox)
    if(!l->cmp(i->inf,inf)) return i;
  return NULL;
}

Pilha *novaPilha(){
  Pilha *p = uffslloc(sizeof(Pilha));
  p->tam = 0;
  p->topo = NULL;
  return p;
}

void push(Pilha *p,void *inf){
  Nodo *novo = novoNodo(inf);
  if(p->topo){
    p->topo->ant = novo;
    novo->prox = p->topo;
  }
  p->topo = novo;
  p->tam++;
}

void *pop(Pilha *p){
  Nodo *k = p->topo;
  void *inf = k->inf;
  p->topo = k->prox;
  if(p->topo) p->topo->ant = NULL;
  p->tam--;
  return inf;
}

void *topo(Pilha *p){
  return p->topo->inf;
}
