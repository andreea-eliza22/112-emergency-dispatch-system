//RADU Eliza Andreea - 315CC
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//pentru echipajele de interventie
struct unit
{
    int id;
    char type;
    int availability;
};

//pentru incidente
struct incident
{
    int id;
    char priority[7];
    char *description;
    char status[11];
};

//pentru interventii
struct intervention
{
    struct incident *incident;
    struct unit *unit;
};

//nodurile listei de incidente
typedef struct node_inc
{
    struct incident *data;
    struct node_inc *next;
    struct node_inc *prev;
} node_inc;

//definirea listei de incidente
typedef struct TDoubleLinkedList_inc
{
    node_inc *sentinel;
    int len;
} TDoubleLinkedList_inc;

//initializarea listei cu incidentul fictiv
void init_inc(TDoubleLinkedList_inc **list)
{
    *list = malloc(sizeof(TDoubleLinkedList_inc));
    if (*list == NULL) {
        return;
    }
    (*list) -> sentinel = malloc(sizeof(node_inc));
    if ((*list) -> sentinel == NULL) {
        return;
    }
    (*list) -> len = 0;
    (*list) -> sentinel -> data = malloc(sizeof(struct incident));
    if ((*list) -> sentinel -> data == NULL) {
        return;
    }
    (*list) -> sentinel -> data -> id = 0;
    strcpy((*list) -> sentinel -> data -> priority, "low");
    (*list) -> sentinel -> data -> description = malloc(14 * sizeof(char));
    if ((*list) -> sentinel -> data -> description == NULL) {
        return;
    }
    strcpy((*list) -> sentinel -> data -> description, "test incident");
    strcpy((*list) -> sentinel -> data -> status, "solved");
    (*list) -> sentinel -> next = (*list) -> sentinel;
    (*list) -> sentinel -> prev = (*list) -> sentinel;
}

//adaugarea unui element la sfarsitul listei de incidente
int add_end_inc(TDoubleLinkedList_inc *list, struct incident *inc)
{
    if (!list) {
        return -1;
    }
    node_inc *nou = malloc(sizeof(node_inc));
    if (!nou) {
        return -1;
    }
    nou -> data = inc;
    nou -> prev = list -> sentinel -> prev;
    nou -> next = list -> sentinel;
    list -> sentinel -> prev -> next = nou;
    list -> sentinel -> prev = nou;
    (list -> len)++;
    return 1;
}

//eliberarea listei de incidente
void free_list_inc(TDoubleLinkedList_inc **list)
{
    if (list == NULL || *list == NULL) {
        return;
    }
    node_inc *curr = (*list) -> sentinel -> next;
    node_inc *next_node;
    while (curr != (*list) -> sentinel) {
        next_node = curr -> next;
        if (curr -> data) {
            free(curr -> data -> description);
            free(curr -> data);
        }
        free(curr);
        curr = next_node;
    }
    if ((*list) -> sentinel -> data) {
        free((*list) -> sentinel -> data -> description);
        free((*list) -> sentinel -> data);
    }
    free((*list) -> sentinel);
    free(*list);
    *list = NULL;
}

//nodurile listei de interventii
typedef struct node_int
{
    struct intervention *data;
    struct node_int *prev;
    struct node_int *next;
} node_int;

//definirea listei de interventii
typedef struct TDoubleLinkedList_int
{
    node_int *sentinel;
    int len;
} TDoubleLinkedList_int;

//initializarea listei de interventii
void init_int(TDoubleLinkedList_int **Int)
{
    *Int = malloc(sizeof(TDoubleLinkedList_int));
    if (*Int == NULL) {
        return;
    }
    (*Int) -> sentinel = malloc(sizeof(node_int));
    if ((*Int) -> sentinel == NULL) {
        return;
    }
    (*Int) -> len = 0;
    (*Int) -> sentinel -> data = malloc(sizeof(struct intervention));
    if ((*Int) -> sentinel -> data == NULL) {
        return;
    }
    (*Int) -> sentinel -> data -> incident = NULL;
    (*Int) -> sentinel -> data -> unit = NULL;
    (*Int) -> sentinel -> next = (*Int) -> sentinel;
    (*Int) -> sentinel -> prev = (*Int) -> sentinel;
}

//sterge o interventie data din lista de interventii
void elim_int(TDoubleLinkedList_int *list, struct intervention *Int)
{
    if (list == NULL) {
        return;
    }
    node_int *tmp = list -> sentinel -> next;
    while (tmp != list -> sentinel) {
        if (tmp -> data == Int) {
            tmp -> next -> prev = tmp -> prev;
            tmp -> prev -> next = tmp -> next;
            free(tmp -> data);
            free(tmp);
            (list -> len)--;
            return;
        }
        tmp = tmp -> next;
    }
}

//adauga o interventie la sfarsitul listei de interventii
int add_end_int(TDoubleLinkedList_int *list, struct intervention *Int)
{
    if (!list) {
        return -1;
    }
    node_int *nou = malloc(sizeof(node_int));
    if (!nou) {
        return -1;
    }
    nou -> data = Int;
    nou -> prev = list -> sentinel -> prev;
    nou -> next = list -> sentinel;
    list -> sentinel -> prev -> next = nou;
    list -> sentinel -> prev = nou;
    (list -> len)++;
    return 1;
}

//elibereaza lista de interventii
void free_list_int(TDoubleLinkedList_int **list)
{
    if (list == NULL || *list == NULL)
        return;
    node_int *curr = (*list) -> sentinel -> next;
    node_int *next_node;
    while (curr != (*list) -> sentinel) {
        next_node = curr -> next;
        if (curr -> data) {
            free(curr -> data);
        }
        free(curr);
        curr = next_node;
    }
    if ((*list) -> sentinel -> data) {
        free((*list) -> sentinel -> data);
    }
    free((*list) -> sentinel);
    free(*list);
    *list = NULL;
}

//definirea unei cozi de incidente
typedef struct Queue_inc
{
    struct node_queue_inc *head, *tail;
    int len;
} Queue_inc;

//definirea nodurilor dintr-o coada de incidente
typedef struct node_queue_inc
{
    node_inc *data;
    struct node_queue_inc *next;
} node_queue_inc;

//initializarea unei cozi de incidente
void initQueue_inc(Queue_inc **q)
{
    *q = malloc(sizeof(Queue_inc));
    if (!(*q)) {
        return;
    }
    (*q) -> len = 0;
    (*q) -> head = (*q) -> tail = NULL;
}

//adaugarea unui incident la sfarsitul unei cozi de incidente
void push_inc(Queue_inc *q, node_inc *nod)
{
    if (q == NULL) {
        return;
    }
    node_queue_inc *nou = malloc(sizeof(node_queue_inc));
    if (nou == NULL) {
        return;
    }
    nou -> data = nod;
    nou -> next = NULL;
    if (q -> tail == NULL) {
        q -> head = q -> tail = nou;
    } else {
        q -> tail -> next = nou;
        q -> tail = nou;
    }
    (q -> len)++;
    return;
}

//adaugarea la inceput a unui incident intr-o coada de incidente
void push_front_inc(Queue_inc *q, node_inc *nod)
{
    if (q == NULL) {
        return;
    }
    node_queue_inc *nou = malloc(sizeof(node_queue_inc));
    if (nou == NULL) {
        return;
    }
    nou -> data = nod;
    nou -> next = q -> head;
    q -> head = nou;
    (q -> len)++;
}

//elimina primul incident dintr-o coada de incidente
void pop_inc(Queue_inc *q)
{
    if (q == NULL || q -> head == NULL) {
        return;
    }
    node_queue_inc *deSters = q -> head;
    q -> head = q -> head -> next;
    if (q -> head == NULL) {
        q -> tail = NULL;
    }
    free(deSters);
    (q -> len)--;
}

//elibereaza o coada de incidente
void freeQueue_inc(Queue_inc **q)
{
    node_queue_inc *curr = (*q) -> head, *tmp;
    while (curr != NULL) {
        tmp = curr;
        curr = curr -> next;
        free(tmp);
    }
    free(*q);
    *q = NULL;
}

//verifica daca o coada de incidente este vida
int is_empty_inc(Queue_inc *q)
{
    if (q == NULL || q -> head == NULL) {
        return 1;
    }
    return 0;
}

//defineste o coada de pointeri catre catre echipajele de interventie
typedef struct Queue_units
{
    struct node_units *head, *tail;
    int len;
} Queue_units;

//defineste un nod din coada de pointeri catre echipajele de interventie
typedef struct node_units
{
    struct unit *data;
    struct node_units *next;
} node_units;

//initializeaza coada de pointeri catre echipajele de interventie
void initQueue_units(Queue_units **q)
{
    *q = malloc(sizeof(Queue_units));
    if (!(*q)) {
        return;
    }
    (*q) -> len = 0;
    (*q) -> head = (*q) -> tail = NULL;
}

//adauga in coada un pointer catre un echipaj de interventie
void push_units(Queue_units *q, struct unit *data)
{
    if (q == NULL) {
        return;
    }
    node_units *nou = malloc(sizeof(node_units));
    if (nou == NULL) {
        return;
    }
    nou -> data = data;
    nou -> next = NULL;
    if (q -> tail == NULL) {
        q -> head = q -> tail = nou;
    } else {
        q -> tail -> next = nou;
        q -> tail = nou;
    }
    (q -> len)++;
    return;
}

//elimina primul element din coada de pointeri catre echipajele de interventie
void pop_units(Queue_units *q)
{
    if (q == NULL || q -> head == NULL) {
        return;
    }
    node_units *deSters = q -> head;
    q -> head = q -> head -> next;
    if (q -> head == NULL) {
        q -> tail = NULL;
    }
    free(deSters);
    (q -> len)--;
}

//elibereaza coada de pointeri catre echipajele de interventie
void freeQueue_units(Queue_units **q)
{
    node_units *curr = (*q) -> head, *tmp;
    while (curr != NULL) {
        tmp = curr;
        curr = curr -> next;
        free(tmp);
    }
    free(*q);
    *q = NULL;
}

//verifica daca este vida coada de pointeri catre echipajele de interventie
int is_empty_units(Queue_units *q)
{
    if (q == NULL || q -> head == NULL) {
        return 1;
    }
    return 0;
}

//definirea stivei interventiilor care au fost demarate
typedef struct Stack
{
    struct node_stack_int *top;
    int len;
} Stack;

//definirea unui nod in stiva de interventii demarate
typedef struct node_stack_int
{
    struct intervention *data;
    struct node_stack_int *next;
} node_stack_int;

//initializeaza stiva
void initStack(Stack **s)
{
    *s = malloc(sizeof(Stack));
    (*s) -> len = 0;
    (*s) -> top = NULL;
}

//adauga un element in varful stivei
void add_Stack(Stack *s, node_stack_int *nou)
{
    if (s == NULL) {
        return;
    }
    nou -> next = s -> top;
    s -> top = nou;
    (s -> len)++;
}

//elimina elementul din varful stivei
void pop_Stack(Stack *s)
{
    if (s == NULL || s -> top == NULL) {
        return;
    }
    node_stack_int *deSters = s -> top;
    s -> top = s -> top -> next;
    free(deSters);
    (s -> len)--;
}

//elibereaza stiva
void freeStack(Stack **s)
{
    node_stack_int *curr = (*s) -> top;
    node_stack_int *tmp;
    while (curr != NULL) {
        tmp = curr;
        curr = curr -> next;
        free(tmp);
    }
    free(*s);
    *s = NULL;
}

void ADD_INCIDENT(struct incident *inc, Queue_inc *queue_high,
                  Queue_inc *queue_medium, Queue_inc *queue_low, 
                  TDoubleLinkedList_inc *incidents)
{
    //setam statusul incidentului nou la "queued"
    //apoi il adaugam in lista de incidente
    strcpy(inc -> status, "queued");
    add_end_inc(incidents, inc);
    //in functie de prioritatea incidentului,
    //acesta va fi adaugat in coada specifica
    node_inc *nod = incidents -> sentinel ->prev;
    if (strcmp(inc -> priority, "high") == 0) {
        push_inc(queue_high, nod);
    } else if (strcmp(inc -> priority, "medium") == 0) {
        push_inc(queue_medium, nod);
    } else if (strcmp(inc -> priority, "low") == 0) {
        push_inc(queue_low, nod);
    }
}

//daca incidentul exista, afisam detaliile despre acesta
void SHOW_INCIDENT(struct incident *inc, FILE *f_out)
{
    if (inc == NULL) {
        return;
    }
    fprintf(f_out, "Incident %d has %s priority,", inc -> id, inc -> priority);
    fprintf(f_out, " the following description: \"%s\"", inc -> description);
    fprintf(f_out, " and is %s\n", inc -> status);
}

//determina numarul echipajelor de interventie disponibile
void CHECK_UNITS_AVAILABILITY(Queue_units *queue_available_units, FILE *f_out)
{
    fprintf(f_out, "Number of available units: ");
    fprintf(f_out, "%d\n", queue_available_units -> len);
}

//se afiseaza detaliile despre echipajul de interventie dat
void SHOW_UNIT(struct unit *echipaj, FILE *f_out)
{
    fprintf(f_out, "Unit %d is type %c", echipaj -> id, echipaj -> type);
    if (echipaj -> availability == 1) {
        fprintf(f_out, " and is available\n");
    } else if (echipaj -> availability == 0) {
        fprintf(f_out, " and is unavailable\n");
    }
}

void DISPATCH(Queue_inc *queue_high, Queue_inc *queue_medium,
     Queue_inc *queue_low, Queue_units *queue_available_units,
     Stack *interventii_demarate, TDoubleLinkedList_int *interventions, 
     FILE *f_out)
{
    //verificam daca exista incidente ce trebuie remediate in cozile de 
    //asteptare si echipaje de interventie disponibile in coada
    //de disponibiliate
    if ((is_empty_inc(queue_high) && is_empty_inc(queue_medium)
     && is_empty_inc(queue_low)) || is_empty_units(queue_available_units)) {
        fprintf(f_out, "INVALID OPERATION! ERROR 404\n");
        return;
    }
    //daca avem incidente ce trebuie remediate,
    //incepem cu evenimentele in functie de prioritate
    //intai verificam coada de prioritate high
    if (!is_empty_inc(queue_high)) {
        //schimbam statusul incidentului la "intervened" in coada de asteptare
        strcpy(queue_high -> head -> data -> data -> status, "intervened");
        //setam primul echipaj de interventie din coada de disponibilitate
        //ca indisponibil
        queue_available_units -> head -> data -> availability = 0;
        //adaugam incidentul la sfarsitul listei de interventii
        struct intervention *nou_int = malloc(sizeof(struct intervention));
        nou_int -> incident = queue_high -> head -> data -> data;
        nou_int -> unit = queue_available_units -> head -> data;
        add_end_int(interventions, nou_int);
        //salvam in stiva de interventii demarate un pointer catre interventie
        node_stack_int *nod_stack = malloc(sizeof(node_stack_int));
        nod_stack -> data = nou_int;
        nod_stack -> next = NULL;
        add_Stack(interventii_demarate, nod_stack);
        //eliminam incidentul din coada de asteptare
        pop_inc(queue_high);
        //eliminam echipajul de interventie devenit indisponibil (adica primul)
        //din coada de disponibilitate
        pop_units(queue_available_units);
        return;
    }
    //daca queue_high e vida, trecem la urmatoarea prioritate, cea medie
    if (!is_empty_inc(queue_medium)) {
        //schimbam statusul incidentului la "intervened" in coada de asteptare
        strcpy(queue_medium -> head -> data -> data -> status, "intervened");
        //setam primul echipaj de interventie din coada de disponibilitate
        //ca indisponibil
        queue_available_units -> head -> data -> availability = 0;
        //adaugam incidentul la sfarsitul listei de interventii
        struct intervention *nou_int = malloc(sizeof(struct intervention));
        nou_int -> incident = queue_medium -> head -> data -> data;
        nou_int -> unit = queue_available_units -> head -> data;
        add_end_int(interventions, nou_int);
        //salvam in stiva de interventii demarate un pointer catre interventie
        node_stack_int *nod_stack = malloc(sizeof(node_stack_int));
        nod_stack -> data = nou_int;
        nod_stack -> next = NULL;
        add_Stack(interventii_demarate, nod_stack);
        //eliminam incidentul din coada de asteptare
        pop_inc(queue_medium);
        //eliminam echipajul de interventie devenit indisponibil (adica primul)
        //din coada de disponibilitate
        pop_units(queue_available_units);
        return;
    }
    //daca ambele cozi de prioritate high si medium sunt vide,
    //atunci trecem la prioritatea low
    if (!is_empty_inc(queue_low)) {
        //schimbam statusul incidentului la "intervened" in coada de asteptare
        strcpy(queue_low -> head -> data -> data -> status, "intervened");
        //setam primul echipaj de interventie din coada de disponibilitate
        //ca indisponibil
        queue_available_units -> head -> data -> availability = 0;
        //adaugam incidentul la sfarsitul listei de interventii
        struct intervention *nou_int = malloc(sizeof(struct intervention));
        nou_int -> incident = queue_low -> head -> data -> data;
        nou_int -> unit = queue_available_units -> head -> data;
        add_end_int(interventions, nou_int);
        //salvam in stiva de interventii demarate un pointer catre interventie
        node_stack_int *nod_stack = malloc(sizeof(node_stack_int));
        nod_stack -> data = nou_int;
        nod_stack -> next = NULL;
        add_Stack(interventii_demarate, nod_stack);
        //eliminam incidentul din coada de asteptare
        pop_inc(queue_low);
        //eliminam echipajul de interventie devenit indisponibil (adica primul)
        //din coada de disponibilitate
        pop_units(queue_available_units);
        return;
    }
}

void UNDO_LAST_DISPATCH(Queue_inc *queue_high, Queue_inc *queue_medium,
                        Queue_inc *queue_low, 
                        Queue_units *queue_available_units,
                        Stack *interventii_demarate, 
                        TDoubleLinkedList_int *interventions,
                        TDoubleLinkedList_inc *incidents, FILE *f_out)
{
    //verificam daca exista interventii in stiva de interventii demarate
    if (interventii_demarate == NULL || interventii_demarate -> top == NULL) {
        fprintf(f_out, "INVALID OPERATION! ERROR 404\n");
        return;
    }
    //eliminam din stiva interventiile care apar rezolvate
    while (interventii_demarate -> top != NULL &&
          strcmp(interventii_demarate -> top -> data -> incident -> status,
          "solved") == 0) {
        pop_Stack(interventii_demarate);
          }
    if (interventii_demarate -> top == NULL) {
        fprintf(f_out, "INVALID OPERATION! ERROR 404\n");
        return;
    }
    //am gasit o interventie care nu a fost inca finalizata
    //schimbam statusul interventiei gasite la "queued"
    strcpy(interventii_demarate -> top -> data -> incident -> status, 
           "queued");
    //echipajul de interventie asociat acesteia devine disponibil
    //si este adaugat la sfarsitul cozii de disponibilitate
    interventii_demarate -> top -> data -> unit -> availability = 1;
    push_units(queue_available_units,
               interventii_demarate -> top -> data -> unit);
    //gasim interventia dorita
    node_inc *nod = incidents -> sentinel -> next;
    while (nod != incidents -> sentinel && nod -> data != 
          interventii_demarate -> top -> data -> incident) {
        nod = nod -> next;
          }
    //adaugam interventia sistata la inceputul cozii sale specifice
    //de asteptare
    if (strcmp((interventii_demarate -> top -> data -> incident -> priority),
               "high") == 0) {
        push_front_inc(queue_high, nod);
    } else if (strcmp(
                (interventii_demarate -> top -> data -> incident -> priority),
                "medium") == 0) {
        push_front_inc(queue_medium, nod);
    } else if (strcmp(
                (interventii_demarate -> top -> data -> incident -> priority),
                    "low") == 0) {
        push_front_inc(queue_low, nod);
    }
    //stergem interventia din lista de interventii
    elim_int(interventions, interventii_demarate -> top -> data);
    //eliminam interventia din varful stivei de interventii demarate
    pop_Stack(interventii_demarate);
}

void SOLVED_INCIDENT(Queue_units *queue_available_units,
                     Stack *interventii_demarate, int id_incident, FILE *f_out)
{
    if (interventii_demarate == NULL || interventii_demarate -> top == NULL) {
        fprintf(f_out, "INVALID OPERATION! ERROR 404\n");
        return;
    }
    //cautam interventia demarata pentru remedierea incidentului dat
    node_stack_int *nod = interventii_demarate -> top;
    while (nod != NULL && nod -> data -> incident -> id != id_incident) {
        nod = nod -> next;
    }
    if (nod == NULL || strcmp(nod -> data -> incident -> status,
        "intervened") != 0) {
        fprintf(f_out, "INVALID OPERATION! ERROR 404\n");
        return;
    }
    //daca incidentul este rezolvat, il ignoram
    if (strcmp(nod -> data ->incident -> status, "solved") == 0) {
        return;
    }
    //marcam incidentul ca fiind rezolvat
    strcpy(nod -> data -> incident -> status, "solved");
    //echipajul de interventie asociat incidentului devine disponibil
    nod -> data -> unit -> availability = 1;
    //introducem echipajul de interventie la finalul cozii de disponibilitate
    push_units(queue_available_units, nod -> data -> unit);
}

void SHOW_INTERVENTIONS(TDoubleLinkedList_int *interventions, FILE *f_out)
{
    //daca nu s-a demarat inca nicio interventie
    if (interventions -> sentinel -> next == interventions -> sentinel) {
        fprintf(f_out, "No intervention has been initiated\n");
        return;
    }
    //afisam detalii despre toate interventiile din sistem,
    //in ordinea in care au fost memorate in lista de interventii
    node_int *tmp = interventions -> sentinel -> next;
    while (tmp != interventions -> sentinel) {
        fprintf(f_out, "Incident %d ", tmp -> data -> incident -> id);
        fprintf(f_out, "was assigned to unit ");
        fprintf(f_out, "%d", tmp -> data -> unit -> id);
        fprintf(f_out, ", and has the following status: ");
        fprintf(f_out, "\"%s\"\n", tmp -> data -> incident -> status);
        tmp = tmp -> next;
    }
}

int main()
{
    FILE *f;
    f = fopen("tema1.in", "r");
    FILE *f_out = fopen("tema1.out", "w");
    if (f_out == NULL) {
        printf("eroare");
        return 1;
    }
    if (f == NULL) {
        printf("eroare");
        return 1;
    }
    struct unit interventii[50];
    Queue_units *queue_available_units;
    initQueue_units(&queue_available_units);
    int n;
    fscanf(f, "%d", &n);
    int i;
    //citim vectorul de interventii
    for (i = 0; i < n; i++) {
        fscanf(f, "%d %c", &interventii[i].id, &interventii[i].type);
        interventii[i].availability = 1;
        //toate echipajele de interventii sunt disponibile initial,
        //deci le adaugam in coada de disponibilitate
        push_units(queue_available_units, &interventii[i]);
    }
    int m;
    fscanf(f, "%d", &m);
    //ne definim cozile de prioritate
    Queue_inc *queue_high, *queue_medium, *queue_low;
    initQueue_inc(&queue_high);
    initQueue_inc(&queue_medium);
    initQueue_inc(&queue_low);
    //definim lista de incidente
    TDoubleLinkedList_inc *incidents;
    init_inc(&incidents);
    //definim stiva de interventii demarate
    Stack *interventii_demarate;
    initStack(&interventii_demarate);
    //definim lista de interventii
    TDoubleLinkedList_int *interventions;
    init_int(&interventions);
    for (i = 0; i < m; i++) {
        char functionalitate[100];
        fscanf(f, "%s", functionalitate);
        if (strcmp(functionalitate, "ADD_INCIDENT") == 0) {
            int ID;
            char prioritate[7];
            fscanf(f, "%d %s", &ID, prioritate);
            char c = fgetc(f);
            //extragem textul dintre ghilimele
            while (c != '"' && c != EOF) {
                c = fgetc(f);
            }
            char *descriere = (char *)malloc(100 * sizeof(char));
            fgets(descriere, 100, f);
            int len = strlen(descriere);
            if (len > 0 && descriere[len - 1] == '\n') {
                descriere[len - 1] = '\0';
                len--;
            }
            if (len > 0 && descriere[len - 1] == '"') {
                descriere[len - 1] = '\0';
                len --;
            }
            descriere = realloc(descriere, len + 1);
            //cream un incident nou
            struct incident *inc = malloc(sizeof(struct incident));
            inc -> id = ID;
            strcpy(inc -> priority, prioritate);
            inc -> description = descriere;
            strcpy(inc -> status, "");
            ADD_INCIDENT(inc, queue_high, queue_medium, queue_low, incidents);
        } else if (strcmp(functionalitate, "SHOW_INCIDENT") == 0) {
            int ID;
            fscanf(f, "%d", &ID);
            //cautam incidentul cu id-ul ID
            node_inc *tmp = incidents -> sentinel -> next;
            while (tmp != incidents -> sentinel && tmp -> data -> id != ID) {
                tmp = tmp -> next;
            }
            if (tmp == incidents -> sentinel) {
                fprintf(f_out, "INVALID OPERATION! ERROR 404\n");
            } else {
                SHOW_INCIDENT(tmp -> data, f_out);
            }
        } else if (strcmp(functionalitate, "CHECK_UNITS_AVAILABILITY") == 0) {
            CHECK_UNITS_AVAILABILITY(queue_available_units, f_out);
        } else if (strcmp(functionalitate, "SHOW_UNIT") == 0) {
            int ID;
            fscanf(f, "%d", &ID);
            //cautam echipajul de intervente cu id-ul ID
            int ok = 0, j = 0;
            for (j = 0; j < n; j++) {
                if (interventii[j].id == ID) {
                    SHOW_UNIT(&interventii[j], f_out);
                    ok = 1;
                    break;
                }
            }
            if (ok == 0) {
                fprintf(f_out, "INVALID OPERATION! ERROR 404\n");
            }
        } else if (strcmp(functionalitate, "DISPATCH") == 0) {
            DISPATCH(queue_high, queue_medium, queue_low,
                     queue_available_units, interventii_demarate,
                     interventions, f_out);
        } else if (strcmp(functionalitate, "UNDO_LAST_DISPATCH") == 0) {
            UNDO_LAST_DISPATCH(queue_high, queue_medium, queue_low,
                               queue_available_units, interventii_demarate,
                               interventions, incidents, f_out);
        } else if (strcmp(functionalitate, "SOLVED_INCIDENT") == 0) {
            int id;
            fscanf(f, "%d", &id);
            SOLVED_INCIDENT(queue_available_units, interventii_demarate,
                            id, f_out);
        } else if (strcmp(functionalitate, "SHOW_INTERVENTIONS") == 0) {
            SHOW_INTERVENTIONS(interventions, f_out);
        }
    }

    freeQueue_inc(&queue_high);
    freeQueue_inc(&queue_medium);
    freeQueue_inc(&queue_low);
    free_list_inc(&incidents);
    freeStack(&interventii_demarate);
    free_list_int(&interventions);
    freeQueue_units(&queue_available_units);
    fclose(f);
    fclose(f_out);
    return 0;
}