#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>


#define MAX 20
#define NESSUNO -1
#define MIN 2
#define TOT 2
#define P0 0
#define P1 1
#define N 24
#define TRUE 1
#define FALSE 0
#define TEMPO_INTERARRIVO_TURISTI rand() % 4 + 1
int id_global = 0;
typedef struct Cascate {
    // variabili private
    int in_coda;
    int gruppo[TOT];
    int pulmino;
    int turisti_sul_pulman[TOT];
    int turisti_ritorno[TOT];
    int disponibile[TOT];
    int gruppo_formato[TOT];
    int id_turista;
    int viaggio_finito_andata[TOT];
    int viaggio_finito_ritorno[TOT];
    int visita_terminata[TOT];
    int tutti_saliti[TOT];
    int turisti_scesi[TOT];
    int tutti_scesi[TOT];
    int in_viaggio[TOT];
    int sali;
        // variabili condizione
    pthread_mutex_t lock;
    pthread_cond_t attesa_turisti[TOT];
    pthread_cond_t codaT;
    pthread_cond_t attesa_viaggio_finito_andata[TOT];
    pthread_cond_t attesa_viaggio_finito_ritorno[TOT];
    pthread_cond_t attesa_visita_terminata[TOT];
    pthread_cond_t attesa_gruppo_formato[TOT];
    pthread_cond_t attesa_tutti_saliti[TOT];
    pthread_cond_t in_attesa_di_salire[TOT];
    pthread_cond_t attesa_tutti_scesi[TOT];
} Cascate;


struct parametri_autista {
    int id;
    Cascate* c;  
};

// Function Prototypes (to avoid implicit declarations)
void attesa_turisti_andata(Cascate *c, int id);
void attesa_turisti_ritorno(Cascate *c, int id);
void scarico_turisti(Cascate *c, int id);
void attesa_pulmino_andata(Cascate *c, int *pulmino_occupato, int *id);
void attesa_pulmino_ritorno(Cascate *c, int pulmino_occupato, int *id);

void initCascate(Cascate *c) {
    c->in_coda = 0;
    c->pulmino = NESSUNO;
    c->id_turista = 0;
    for (int i = 0; i < TOT; i++) {
        c->turisti_sul_pulman[i] = 0;
        c->turisti_ritorno[i] = 0;
        c->disponibile[i] = FALSE;
        c->viaggio_finito_andata[i] = FALSE;
        c->viaggio_finito_ritorno[i] = 0;
        c->visita_terminata[i] = FALSE;
        c->tutti_saliti[i] = FALSE;
        c->gruppo[i] = 0;
        c->turisti_scesi[i] = 0;
        c->tutti_scesi[i] = FALSE;
        c->gruppo_formato[i] = FALSE;
        c->in_viaggio[i] = FALSE;

        pthread_cond_init(&c->attesa_viaggio_finito_andata[i], NULL);
        pthread_cond_init(&c->attesa_viaggio_finito_ritorno[i], NULL);
        pthread_cond_init(&c->attesa_visita_terminata[i], NULL);
        pthread_cond_init(&c->attesa_turisti[i], NULL);
        pthread_cond_init(&c->attesa_tutti_scesi[i],NULL);
        pthread_cond_init(&c->attesa_gruppo_formato[i],NULL);
        pthread_cond_init(&c->in_attesa_di_salire[i],NULL);
    }
    pthread_mutex_init(&c->lock, NULL);
    pthread_cond_init(&c->codaT, NULL);
    c->sali = FALSE;
}

void* autista(void *arg) {
    struct parametri_autista* p = (struct parametri_autista*) arg;
    Cascate *c = p->c;
    int id = p->id;

    while (1) {
        attesa_turisti_andata(c, id);

        int trip_duration;
        trip_duration = rand () % 10 + 1;
       
        printf("Il bus %d sta guidando verso le cascate per %d secondi...\n", id, trip_duration);
        sleep(trip_duration);
        printf("Il bus %d è arrivato alle cascate\n",id);
        sleep(1);
        printf("L'autista del bus %d sta attendendo che i visitatori terminino la visita..\n",id);
        attesa_turisti_ritorno(c, id);
        trip_duration = rand() % 10 + 1;
        printf("Il bus %d sta guidando verso l'origine per %d secondi...\n", id, trip_duration);
        sleep(trip_duration);

        scarico_turisti(c, id);
    }

    return NULL;
}

void* visitatore(void *arg) {
    Cascate *c = (Cascate*) arg;
    int pulmino_occupato = NESSUNO;
    int id;
    id_global++;

    attesa_pulmino_andata(c, &pulmino_occupato, &id);

    int visit_duration;
    visit_duration = rand() % 10 + 1;
    printf("Il turista con id %d sta visitando le cascate per %d secondi...\n", id, visit_duration);
    sleep(visit_duration);

    attesa_pulmino_ritorno(c, pulmino_occupato, &id);

    return NULL;
}

int main() {
    srand(time(NULL));  

    Cascate cascate;
    initCascate(&cascate);
    pthread_t visitors[N];
    pthread_t drivers[TOT];
    int driver_ids[TOT] = {P0, P1};
    struct parametri_autista p[TOT] = {{P0, &cascate}, {P1, &cascate}};

    
    
    for (int i = 0; i < TOT; i++) {
        pthread_create(&drivers[i], NULL, autista, &p[i]);
        sleep(rand() % 2 + 1);
    }
    for (int i = 0; i < N; i++) {
        pthread_create(&visitors[i], NULL, visitatore, &cascate);
        sleep(TEMPO_INTERARRIVO_TURISTI);
    }
    
    
    

    for (int i = 0; i < N; i++) {
        pthread_join(visitors[i], NULL);
    }

    for (int i = 0; i < TOT; i++) {
        pthread_join(drivers[i], NULL);
    }

    return 0;
}

void attesa_turisti_andata(Cascate *c, int id) {
    pthread_mutex_lock(&c->lock);
    printf("\033[1;34mIl bus %d è arrivato a Villa Minozzo..\033[0m\n",id);

    c->disponibile[id] = TRUE;
    c->viaggio_finito_andata[id] = FALSE;
    c->in_viaggio[id] = FALSE;
    if (c->pulmino == NESSUNO) {
        
        c->pulmino = id;
    }

    while (c->pulmino != id || c->in_coda < MIN)  {
        pthread_cond_wait(&c->attesa_turisti[id], &c->lock);
    }
    c->gruppo[id] = (c->in_coda > MAX) ? MAX : c->in_coda;
    c->sali= TRUE;
    c->gruppo_formato[id] = TRUE;
    c->in_coda -= c->gruppo[id];
    printf("\033[1;34mL'autista del pullman %d si è svegliato ed è pronto per formare il gruppo..\033[0m\n",id);
    for (int i = 0; i < c->gruppo[id]; i++)
    {   
        pthread_cond_signal(&c->codaT);
        
    }
    c->disponibile[id] = FALSE;
    for (int i = 0; i < TOT; i++)
        {
            if (c->disponibile[i])
            {
                c->pulmino = i;
                break;
            }
        }
    while (!(c->tutti_saliti[id]))
    {
        pthread_cond_wait(&c->attesa_tutti_saliti[id],&c->lock);
    }
    c->gruppo_formato[id] = FALSE;
    c->tutti_saliti[id] = FALSE;
    c->sali = FALSE;
    printf("\033[1;31mGruppo del pullman %d formato da %d persone\033[0m\n",id,c->gruppo[id]);
    sleep(1);
    printf("Tutti i turisti del gruppo sono saliti sul pullman %d\n",id);
    sleep(1);
    printf("\033[1;32mIl bus %d è partito da Villa Minozzo con %d turisti a bordo\033[0m\n",id,c->turisti_sul_pulman[id]);
    sleep(1);
    if (c->pulmino == id) {
        c->pulmino = NESSUNO;  
    }
    pthread_mutex_unlock(&c->lock);

}

void attesa_turisti_ritorno(Cascate *c, int id) {
    pthread_mutex_lock(&c->lock);
    c->viaggio_finito_ritorno[id] = FALSE;
    c->viaggio_finito_andata[id] = TRUE;
    for (int i = 0; i < c->gruppo[id]; i++) {
        pthread_cond_signal(&c->attesa_viaggio_finito_andata[id]);
    }

    while (!c->visita_terminata[id]) {
        pthread_cond_wait(&c->attesa_visita_terminata[id], &c->lock);
    }
    c->visita_terminata[id] = FALSE;
    printf("\033[1;32mIl bus %d sta partendo dalle cascate con %d turisti a bordo..\033[0m\n", id, c->turisti_sul_pulman[id]);
    sleep(1);

    pthread_mutex_unlock(&c->lock);
}

void scarico_turisti(Cascate *c, int id) {
    pthread_mutex_lock(&c->lock);

    c->viaggio_finito_ritorno[id] = TRUE;
    for (int i = 0; i < c->turisti_sul_pulman[id]; i++) {
        pthread_cond_signal(&c->attesa_viaggio_finito_ritorno[id]);
    }

    c->turisti_sul_pulman[id] = 0;
    while (!(c->tutti_scesi[id]))
    {
        pthread_cond_wait(&c->attesa_tutti_scesi[id],&c->lock);
    }
    c->tutti_scesi[id] = FALSE;
    c->turisti_ritorno[id] = 0;
    c->turisti_scesi[id] =0;
    printf("Il bus %d è tornato ed è pronto per il prossimo viaggio\n", id);
    sleep(1);
    pthread_mutex_unlock(&c->lock);

    
}

void attesa_pulmino_andata(Cascate *c, int *pulmino_occupato, int *id) {
    pthread_mutex_lock(&c->lock);
    c->id_turista++;
    *id = c->id_turista;
    c->in_coda++;
    printf("Il turista con id %d è arrivato a Villa Minozzo..\n",*id);

    if (c->in_coda >= MIN && (c->disponibile[P0] || c->disponibile[P1]))
    {

            *pulmino_occupato = c->pulmino;
            pthread_cond_signal(&c->attesa_turisti[*pulmino_occupato]);
    }
    
    else
    {
        while (!(c->sali) || c->in_coda < MIN || !(c->disponibile[P0] || c->disponibile[P1]))
        {
            pthread_cond_wait(&c->codaT,&c->lock);
            for (int i = 0; i < TOT; i++)
            {
                if (c->gruppo_formato[i])
                {
						*pulmino_occupato = i;
                        pthread_cond_signal(&c->attesa_gruppo_formato[*pulmino_occupato]);
                        printf("Il turista con id %d è salito sul pullman %d\n",*id,*pulmino_occupato);
                        sleep(1);

                    break;
                }
            }
            break;
            
        }
    }
    while (!(c->gruppo_formato[P0]) &&  !(c->gruppo_formato[P1]))
    {
        pthread_cond_wait(&c->attesa_gruppo_formato[*pulmino_occupato],&c->lock);
        pthread_cond_signal(&c->attesa_gruppo_formato[*pulmino_occupato]);
        printf("Il turista con id %d è salito sul pullman %d\n",*id,*pulmino_occupato);
        sleep(1);
    }
    c->turisti_sul_pulman[*pulmino_occupato]++;

    if (c->turisti_sul_pulman[*pulmino_occupato] == c->gruppo[*pulmino_occupato])
    {   
        c->tutti_saliti[*pulmino_occupato] = TRUE;
        pthread_cond_signal(&c->attesa_tutti_saliti[*pulmino_occupato]);
    }
    while (!(c->viaggio_finito_andata[*pulmino_occupato])) {
        pthread_cond_wait(&c->attesa_viaggio_finito_andata[*pulmino_occupato], &c->lock);
    }

    pthread_mutex_unlock(&c->lock);
    }



void attesa_pulmino_ritorno(Cascate *c, int pulmino_occupato, int *id) {
    pthread_mutex_lock(&c->lock);
    sleep(1);
    printf("Il turista con id %d è entrato nel pullman %d per il viaggio di ritorno\n", *id, pulmino_occupato);
    c->turisti_ritorno[pulmino_occupato]++;
    if (c->turisti_ritorno[pulmino_occupato] == c->gruppo[pulmino_occupato]) {
        c->visita_terminata[pulmino_occupato] = TRUE;
        pthread_cond_signal(&c->attesa_visita_terminata[pulmino_occupato]);
    }

    while (!(c->viaggio_finito_ritorno[pulmino_occupato])) {
        pthread_cond_wait(&c->attesa_viaggio_finito_ritorno[pulmino_occupato], &c->lock);
    }
    c->turisti_scesi[pulmino_occupato]++;
    printf("Il turista con id %d è sceso dal pullman %d\n", *id, pulmino_occupato);
    sleep(1);

    if (c->turisti_scesi[pulmino_occupato] == c->gruppo[pulmino_occupato])
    {
        c->tutti_scesi[pulmino_occupato] = TRUE;
        pthread_cond_signal(&c->attesa_tutti_scesi[pulmino_occupato]);
    }
    printf("Il turista con id %d ha finito il viaggio di ritorno con il pullman %d\n", *id, pulmino_occupato);
    sleep(1);

    pthread_mutex_unlock(&c->lock);
}
