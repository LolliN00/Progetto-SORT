# Progetto Cascate SORT

Progetto universitario per il corso di Sistemi Operativi e Reti di Calcolatori (SORT) - Università di Parma.

## Descrizione

Simulazione di un sistema di gestione turistica per visite alle cascate utilizzando programmazione concorrente in C con pthread. Il sistema coordina turisti e autisti attraverso meccanismi di sincronizzazione avanzati.

## Componenti

- **Turisti**: Thread che simulano visitatori in attesa di trasporto
- **Autisti**: Thread che gestiscono pulmini per trasporti andata/ritorno
- **Monitor Cascate**: Struttura di sincronizzazione con mutex e variabili condizione

## File

- `cascate_final.c` - Implementazione completa del sistema
- `cascate_pseudo.c` - Pseudocodice di riferimento
- `relazione_cascate.pdf` - Documentazione tecnica del progetto

## Compilazione

```bash
gcc -pthread cascate_final.c -o cascate
```

## Esecuzione

```bash
./cascate
```

## Caratteristiche

- Gestione di 2 pulmini in parallelo
- Formazione dinamica di gruppi turistici
- Sincronizzazione thread-safe per viaggi coordinati
- Simulazione tempi di interarrivo casuali