#include<stdio.h>

typedef struct lista* position;


typedef struct lista{
    int broj;
    position next;
}lista;

typedef struct dvostrukaLista* position2;

typedef struct dvostrukaLista{
    int elem;
    position2 prev;
    position2 next;
}dblista;

int unosX(position p, int x, int y){
    position new = (position) malloc (sizeof(lista));
    //provjera
    position prev = p;
    p=p->next;
    new->broj=x;
    while(p!=NULL && (p->broj)!=y){
        prev = prev->next;
        p=p->next;
    }
    if(p==NULL) return -1;
    
    if(x+y<20){
        new->next = p->next;
        p->next = new;
    }
    else{
        prev->next = new;
        new->next = p;

    }
}

int unos(position2 p, int a, int b){
position2 newB = malloc(sizeof(dblista));
if(newB==NULL){
    printf("Greska pri alociranju memorije!\n");
    return -1;
}
p= p->next;
while(p!=NULL && (p->elem)!=b){
    p=p->next;
}
if(p==NULL){
    printf("Element %d ne postoji u listi!\n", b);
    return -1;
}
newB->next = p->next;
newB->elem = a;

if(p->next!=NULL){
    p->next->prev = newB;
}
p->next = newB;
newB->prev = p;
return 0;
}
int ispis(position p){
    if(p->next==NULL){
        printf("Lista je prazna!\n");
        return -1;
    }
    while(p->next!=NULL){
        p=p->next;
        printf("%d", p->broj);
    }
    printf("\n");
    return 0;
}

int unosP(int br, position p){
    position pok=p->next;
    p->next = malloc(sizeof(lista));
    if(!p->next){
        printf("Greska pri alociranju memorije!\n");
        return -1;
    }
    p->next->broj=br;
    p->next->next=pok;
    return 0;
}

int unosK(int br, position p){
    while(p->next!=NULL){
        p=p->next;
    }
    p->next= malloc(sizeof(lista));

    if(p->next==NULL){
        printf("Greska pri alociranju memorije!\n");
        return -1;
    }
    (p->next)->broj=br;
    (p->next)->next=NULL;
    return 0;
}

int brisiMin(position p){
position min = p;

while(p->next!=NULL){
    if ((min->next->broj) > (p->next->broj))
        min = p;
    p = p->next;
}
p = min->next;
min->next = p->next;
free(p);
return 0;
}

int main(){
lista head={0, NULL};

unosK(5, &head);
unosK(10, &head);

}