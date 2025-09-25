#define MAX 20
#define MIN 4
#define TOT 2
#define P0 0
#define P1 1

thread autista (int id)
{
    while(1)
    {
        attesa_turisti_andata(Cascate c, id);
        < viaggio di andata >
        attesa_turisti_ritorno(Cascate c, id);
        < viaggio di ritorno >
        scarico_turisti (Cascate c,id)
        < scarico turisti >
    }
}
thread visitatore ()
{
    int pulmino_occupato = NESSUNO;
    attesa_pulmino_andata(Cascate c, *pulmino_occupato);
    < visita cascate >
    attesa_pulmino_ritorno(Cascate c, pulmino_occupato);
}
 typedef Cascate = monitor
{
    //variabili private
    int in_coda = 0;
    bool disponibile = {false,false};
    int gruppo[TOT] = {0,0} 
    int turisti_sul_pullman = {0,0};
    int turisti_ritorno = {0,0};
    bool gruppo_formato[TOT] = {false,false};
    bool viaggio_finito_andata[TOT];
    bool viaggio_finito_ritorno[TOT];
    bool visita_terminata[TOT];
    bool tutti_saliti[TOT];
    int turisti_scesi[TOT];
    bool tutti_scesi[TOT];
    bool sali = FALSE;
    //variabili condizione
    
    cond attesa_turisti[TOT];
    cond codaT;
    cond attesa_viaggio_finito_andata[TOT];
    cond attesa_viaggio_finito_ritorno[TOT];
    cond attesa_visita_terminata[TOT];
    cond attesa_gruppo_formato[TOT];
    cond attesa_tutti_saliti[TOT];
    cond attesa_tutti_scesi[TOT];
    procedure entry attesa_turisti_andata();
    {
        void attesa_turisti_andata(Cascate *c, int id) {
            c->disponibile[id] = TRUE;
            c->viaggio_finito_andata[id] = FALSE;
            c->in_viaggio[id] = FALSE;
            if (c->pulmino == NESSUNO) {
                
                c->pulmino = id;
            }
        
            while (c->pulmino != id || c->in_coda < MIN)  {
                attesa_turisti[id].wait();
            }
            c->gruppo[id] = (c->in_coda > MAX) ? MAX : c->in_coda;
            c->sali= TRUE;
            c->gruppo_formato[id] = TRUE;
            c->in_coda -= c->gruppo[id];
            for (int i = 0; i < c->gruppo[id]; i++)
            {   
                c->codaT.signal();
                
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
                c->attesa_tutti_saliti[id].wait();
            }
            c->gruppo_formato[id] = FALSE;
            c->tutti_saliti[id] = FALSE;
            if (c->pulmino == id) {
                c->pulmino = NESSUNO;
            }        
        }
    }
    procedure entry attesa_turisti_ritorno(Cascate c, int id);
    {
        c->viaggio_finito_ritorno[id] = FALSE;
        c->viaggio_finito_andata[id] = TRUE;
        for (int i = 0; i < c->gruppo[id]; i++) {
            c->attesa_viaggio_finito_andata[id].signal();
        }

        while (!c->visita_terminata[id]) {
            c->attesa_visita_terminata.wait();
        }
        c->visita_terminata[id] = FALSE;
   }
    }
    procedure entry scarico_turisti(Cascate c, int id);
    {
        c->viaggio_finito_ritorno[id] = TRUE;
        for (int i = 0; i < c->turisti_sul_pulman[id]; i++) {
            c->attesa_viaggio_finito_ritorno[id].signal();
        }

        c->turisti_sul_pulman[id] = 0;
        while (!(c->tutti_scesi[id]))
        {
            c->attesa_tutti_scesi[id].wait();
        }
        c->tutti_scesi[id] = FALSE;
        c->turisti_ritorno[id] = 0;
        c->turisti_scesi[id] =0;
    }
    procedure entry attesa_pulmino_andata (int *pulmino_occupato)
    {
        c->in_coda++;
        if (c->in_coda >= MIN && (c->disponibile[P0] || c->disponibile[P1]))
        {

                *pulmino_occupato = c->pulmino;
                c->attesa_turisti[*pulmino_occupato].signal();
        }
        
        else
        {
            while (!(c->sali) || c->in_coda < MIN || !(c->disponibile[P0] || c->disponibile[P1]))
            {
                c->codaT.wait();
                for (int i = 0; i < TOT; i++)
                {
                    if (c->gruppo_formato[i])
                    {
                        *pulmino_occupato = i;
                        c->attesa_gruppo_formato[*pulmino_occupato].signal();
                        break;
                    }
                }
                break;
            }
        }
        while (!(c->gruppo_formato[P0]) &&  !(c->gruppo_formato[P1]))
        {
            c->attesa_gruppo_formato[*pulmino_occupato].wait();
            c->attesa_gruppo_formato[*pulmino_occupato].signal();
        }
        c->turisti_sul_pulman[*pulmino_occupato]++;

        if (c->turisti_sul_pulman[*pulmino_occupato] == c->gruppo[*pulmino_occupato])
        {   
            c->tutti_saliti[*pulmino_occupato] = TRUE;
            c->attesa_tutti_saliti[*pulmino_occupato].signal();
        }
        while (!(c->viaggio_finito_andata[*pulmino_occupato])) {
            c->attesa_viaggio_finito_andata[*pulmino_occupato].wait();
        }
}
    procedure entry attesa_pulmino_ritorno(Cascate* c, pulmino_occupato)
    {
        
        c->turisti_ritorno[pulmino_occupato]++;
        if (c->turisti_ritorno[pulmino_occupato] == c->gruppo[pulmino_occupato]) {
            c->visita_terminata[pulmino_occupato] = TRUE;
            attesa_visita_terminata[*pulmino_occupato].signal();
        }

        while (!(c->viaggio_finito_ritorno[pulmino_occupato])) {
            c->attesa_viaggio_finito_ritorno[pulmino_occupato].wait();
        }
        c->turisti_scesi[pulmino_occupato]++;
        if (c->turisti_scesi[pulmino_occupato] == c->gruppo[pulmino_occupato])
        {
            c->tutti_scesi[pulmino_occupato] = TRUE;
            c->attesa_tutti_scesi[pulmino_occupato].wait();
        }
    }