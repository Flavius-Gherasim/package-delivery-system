#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
// Structura cartierului
struct Cartier
{
    int id;
    char *nume;
};
// Structura pachetului
struct Pachet
{
    int id, idcart, strada, nr, prior, codmsj;
    int a[18];
    float greut;
    char *mesaj;
    char *mesaj_codat;
};
// Structura postasului
struct Postas
{
    int id, nrpachete, vp[50];
    float scor;
};
// functia pentru citire
void citire(int *nrC, int *nrP, struct Cartier **cartier,
            struct Pachet **pachet, struct Postas **postas)
{
    // citire nr cartiere
    scanf("%d", nrC);
    *cartier = (struct Cartier *)malloc(*nrC * sizeof(struct Cartier));
    // alocare dinamica cartier
    *postas = (struct Postas *)malloc(*nrC * sizeof(struct Postas));
    // alocare dinamica postas
    getchar(); // consumare newline
    int i;
    // citire datele cartierului
    for (i = 0; i < *nrC; i++)
    {
        (*cartier)[i].id = i;
        (*postas)[i].id = i;
        char temp[101];
        fgets(temp, 101, stdin);
        temp[strcspn(temp, "\n")] = '\0'; // elimin newline
        (*cartier)[i].nume = (char *)malloc((strlen(temp) + 1) * sizeof(char *));
        // alocare dinamica nume cartier
        strcpy((*cartier)[i].nume, temp);
    }
    // citire nr pachete
    scanf("%d", nrP);
    *pachet = (struct Pachet *)malloc(*nrP * sizeof(struct Pachet));
    // alocare dinamica pachet
    // citire date pachet
    for (i = 0; i < *nrP; i++)
    {
        (*pachet)[i].id = i;
        int j;
        for (j = 0; j < 18; j++)
        {
            scanf("%d", &(*pachet)[i].a[j]);
        }
        scanf("%d%f", &(*pachet)[i].prior, &(*pachet)[i].greut);
        getchar(); // cosumare newline
        char temp[101];
        fgets(temp, 101, stdin);
        temp[strcspn(temp, "\n")] = '\0'; // elimin newline
        (*pachet)[i].mesaj = (char *)malloc((strlen(temp) + 1) * sizeof(char *));
        // alocare dinamica mesaj pachet
        strcpy((*pachet)[i].mesaj, temp);
    }
}
// functie pentru calculare idcartier,strada si nr
void adresa_pachet(struct Pachet **pachet, int *nrP)
{
    int sumtemp, putere;
    int k;
    for (k = 0; k < *nrP; k++)
    {
        sumtemp = 0;
        int i;
        // calculare idcartier
        for (i = 0; i <= 4; i++)
        {
            if ((*pachet)[k].a[i] != 0)
            {
                putere = pow(2, 4 - i);
                sumtemp = sumtemp + putere;
            }
        }
        (*pachet)[k].idcart = sumtemp;
        sumtemp = 0;
        // calculare strada
        for (i = 5; i <= 9; i++)
        {
            if (((*pachet)[k].a[i] != 0))
            {
                putere = pow(2, 9 - i);
                sumtemp = sumtemp + putere;
            }
        }
        (*pachet)[k].strada = sumtemp;
        sumtemp = 0;
        // calculare nr
        for (i = 10; i <= 17; i++)
        {
            if (((*pachet)[k].a[i] != 0))
            {
                putere = pow(2, 17 - i);
                sumtemp = sumtemp + putere;
            }
        }
        (*pachet)[k].nr = sumtemp;
    }
}

// functie pentru distribuirea pachetelor
void distrib_pachet_postas(struct Pachet **pachet,
                           int *nrP, struct Postas **postas, int *nrC)
{
    int i;
    for (i = 0; i < *nrC; i++)
    {
        (*postas)[i].nrpachete = 0;
        int j;
        for (j = 0; j < *nrP; j++)
        {
            if ((*pachet)[j].idcart == (*postas)[i].id)
            {
                (*postas)[i].nrpachete++; // se numara pachetele
                (*postas)[i].vp[(*postas)[i].nrpachete - 1] = (*pachet)[j].id;
                // adaugare id pachet in vectorul de pachete al postasului
            }
        }
    }
}
// functie pentru interschimbare
void schimbare(int *a, int *b)
{
    int aux;
    aux = *a;
    *a = *b;
    *b = aux;
}
// functie pentru sortare pachete
void sort_pack_postas(struct Postas **postas,
                      struct Pachet **pachet, int *nrC, int *nrP)
{
    int i;
    for (i = 0; i < *nrC; i++)
    {
        int j;
        for (j = 0; j < (*postas)[i].nrpachete - 1; j++)
        {
            int k;
            for (k = j + 1; k < (*postas)[i].nrpachete; k++)
            {
                if ((*pachet)[(*postas)[i].vp[j]].prior <
                    (*pachet)[(*postas)[i].vp[k]].prior) // verificare prioritati
                {
                    schimbare(&(*postas)[i].vp[j], &(*postas)[i].vp[k]);
                    // interschimbarea pachetelor postasilor
                }
                else if ((*pachet)[(*postas)[i].vp[j]].prior ==
                         (*pachet)[(*postas)[i].vp[k]].prior)
                // cazul in care prioritaile sunt aceleasi
                {
                    if ((*pachet)[(*postas)[i].vp[j]].greut <
                        (*pachet)[(*postas)[i].vp[k]].greut) // verificare greutate
                    {
                        schimbare(&(*postas)[i].vp[j], &(*postas)[i].vp[k]);
                        // interschimbarea pachetelor postasilor
                    }
                }
            }
        }
    }
}
// functie pentru inversare cuvinte sir si stergere semne de punctuatie
char *reverse_sir(char *p)
{
    int i;
    int n = strlen(p);
    char *sir = (char *)malloc((n + 1) * sizeof(char));
    // alocare dinamica pentru sir
    int in, fi;
    int j = -1;
    for (i = n - 1; i >= 0; i--)
    {
        if ((p[i] >= 'a' && p[i] <= 'z') || (p[i] >= 'A' && p[i] <= 'Z') ||
            (p[i] >= '0' && p[i] <= '9') || p[i] == '-')
        // verificare caracter alfanumeric sau cratima
        {
            in = i; // inceputul cuvantului
            while (((p[i] >= 'a' && p[i] <= 'z') || (p[i] >= 'A' && p[i] <= 'Z') ||
                    (p[i] >= '0' && p[i] <= '9') || p[i] == '-') &&
                   i >= 0)
            // verificare caracter alfanumeric sau cratima
            {
                i--;
            }
            fi = i + 1; // finalul cuvantului
            int k;
            // adaugare cuvinte in sir
            for (k = fi; k <= in; k++)
            {
                sir[++j] = p[k];
            }
        }
    }
    sir[j + 1] = '\0'; // final de sir
    return sir;
}
// functie pentru codificarea mesajelor
void codificare(struct Postas **postas, int *nrC,
                struct Pachet **pachet)
{
    int i;
    for (i = 0; i < *nrC; i++)
    {
        int j;
        for (j = 0; j < (*postas)[i].nrpachete; j++)
        {
            char *mesaj_codat = reverse_sir((*pachet)[(*postas)[i].vp[j]].mesaj);
            int k, suma = 0;
            for (k = 0; k <= strlen(mesaj_codat) - 1; k++)
            {
                suma += ((int)mesaj_codat[k]) * k;
                // codificarea initiala (cod ascii*pozitie)
            }
            (*pachet)[(*postas)[i].vp[j]].codmsj = suma;
            (*pachet)[(*postas)[i].vp[j]].codmsj =
                ((*pachet)[(*postas)[i].vp[j]].codmsj) %
                ((*pachet)[(*postas)[i].vp[j]].nr *
                     (*pachet)[(*postas)[i].vp[j]].strada +
                 1);
            // formula finala a codului
        }
    }
}
// functie pentru alterarea codurilor
void modif_cod(int *code, int *id)
{
    int v[34] = {0};
    int copie_id = *id;
    // calculare factori primi pt id
    if (*id == 0)
    {
        v[*id]++;
    }
    else if (*id == 1)
    {
        v[*id]++;
    }
    else
    {
        int p = 2;
        while (copie_id > 1 && p < 32)
        {
            int ok = 0;
            while (copie_id % p == 0)
            {
                ok = 1;
                copie_id = copie_id / p;
            }
            if (ok == 1)
            {
                v[p]++;
            }
            p++;
        }
    }
    int copie_cod = *code;
    // verificare fiecare cifra a codului initial cu cifrele idului
    while (copie_cod > 0)
    {
        int cf = copie_cod % 10;
        if (*id % 10 == cf || (*id >= 10 && *id / 10 % 10 == cf))
        // verificare daca prima sau a doua cifra a idului coincide cu cifra codului
        {
            int i;
            for (i = 0; i < 31; i++)
            {
                if (v[i] > 0)
                {
                    *code ^= (1 << i);
                    // schimbare bit pentru pozitia fiecarui factor prim
                }
            }
            break;
            // iesire dupa ce conditia a fost deja satisfacuta
        }
        copie_cod /= 10;
    }
}
// functie pentru calcularea scorului
void score(struct Postas **postas, int *nrC,
           struct Pachet **pachet, int *nrP)
{
    sort_pack_postas(&(*postas), &(*pachet), &(*nrC), &(*nrP));
    codificare(&(*postas), &(*nrC), &(*pachet));
    int i;
    for (i = 0; i < *nrC; i++)
    {
        int nrpc = 0;
        if ((*postas)[i].nrpachete != 0)
        // verificare existenta pachete pentru postas
        {
            int j;
            for (j = 0; j < (*postas)[i].nrpachete; j++)
            {
                int cod;
                cod = (*pachet)[(*postas)[i].vp[j]].codmsj;
                modif_cod(&(*pachet)[(*postas)[i].vp[j]].codmsj, &(*postas)[i].id);
                if ((*pachet)[(*postas)[i].vp[j]].codmsj == cod)
                // verificare in cazul in care codul nu a fost alterat
                {
                    nrpc++;
                    // nr pachetelor distribuite corect creste
                }
            }
            (*postas)[i].scor = (float)nrpc / (*postas)[i].nrpachete;
            // forumula scorului
        }
        else
        {
            (*postas)[i].scor = 0;
            // scor 0 in cazul inexistentei pachetelor
        }
    }
}
int main()
{
    int task, nrC, nrP;
    struct Cartier *cartier;
    struct Pachet *pachet;
    struct Postas *postas;
    scanf("%d", &task);
    citire(&nrC, &nrP, &cartier, &pachet, &postas);
    adresa_pachet(&pachet, &nrP);
    distrib_pachet_postas(&pachet, &nrP, &postas, &nrC);
    if (task == 1)
    {
        int i;
        for (i = 0; i < nrC; i++)
        {
            printf("%d %s\n", cartier[i].id, cartier[i].nume);
            free(cartier[i].nume);
        }
        for (i = 0; i < nrP; i++)
        {
            printf("%d\n", pachet[i].id);
            int j;
            for (j = 0; j < 17; j++)
            {
                printf("%d ", pachet[i].a[j]);
            }
            printf("%d", pachet[i].a[17]);
            printf("\n");
            printf("%d %.3f\n", pachet[i].prior, pachet[i].greut);
            printf("%s\n", pachet[i].mesaj);
            free(pachet[i].mesaj);
        }
    }
    else if (task == 2)
    {
        int i;
        for (i = 0; i < nrP; i++)
        {
            printf("%d\n", pachet[i].id);
            printf("%d %d %d\n", pachet[i].idcart,
                   pachet[i].strada, pachet[i].nr);
        }
    }
    else if (task == 3)
    {
        int i;
        for (i = 0; i < nrC; i++)
        {
            printf("%d %d\n", postas[i].id, postas[i].nrpachete);
            int j;
            for (j = 0; j < postas[i].nrpachete; j++)
            {
                printf("%d", postas[i].vp[j]);
                if (j != postas[i].nrpachete - 1)
                {
                    printf(" ");
                }
                else
                {
                    printf("\n");
                }
            }
        }
    }
    else if (task == 4)
    {
        sort_pack_postas(&postas, &pachet, &nrC, &nrP);
        int i;
        for (i = 0; i < nrC; i++)
        {
            printf("%d %d\n", postas[i].id, postas[i].nrpachete);
            int j;
            for (j = 0; j < postas[i].nrpachete; j++)
            {
                printf("%d", postas[i].vp[j]);
                if (j != postas[i].nrpachete - 1)
                {
                    printf(" ");
                }
                else
                {
                    printf("\n");
                }
            }
        }
    }
    else if (task == 5)
    {
        sort_pack_postas(&postas, &pachet, &nrC, &nrP);
        codificare(&postas, &nrC, &pachet);
        int i;
        for (i = 0; i < nrC; i++)
        {
            printf("%d %d\n", postas[i].id, postas[i].nrpachete);
            int j;
            for (j = 0; j < postas[i].nrpachete; j++)
            {
                printf("%d %d\n", postas[i].vp[j],
                       pachet[postas[i].vp[j]].codmsj);
            }
        }
    }
    else if (task == 6)
    {
        sort_pack_postas(&postas, &pachet, &nrC, &nrP);
        codificare(&postas, &nrC, &pachet);
        int i;
        for (i = 0; i < nrC; i++)
        {
            printf("%d %d\n", postas[i].id, postas[i].nrpachete);
            int j;
            for (j = 0; j < postas[i].nrpachete; j++)
            {
                modif_cod(&pachet[postas[i].vp[j]].codmsj,
                          &postas[i].id);
                printf("%d %d\n", postas[i].vp[j],
                       pachet[postas[i].vp[j]].codmsj);
            }
        }
    }
    else if (task == 7)
    {
        score(&postas, &nrC, &pachet, &nrP);
        int i;
        for (i = 0; i < nrC; i++)
        {
            printf("%d %.3f\n", postas[i].id, postas[i].scor);
        }
    }
    return 0;
}