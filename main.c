/* Naftica Ovidiu-Constantin - 314CD */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef struct satelit
{
    int frecventa;
    char nume[700];
    struct satelit *left, *right;
} *satelit;
typedef struct
{
    int size;
    int maxHeapSize;
    satelit *elem;
} MinHeap;
satelit createNode(int frecventa, char nume[])
{
    satelit nod = malloc(sizeof(struct satelit));
    nod->frecventa = frecventa;
    strcpy(nod->nume, nume);
    nod->left = NULL;
    nod->right = NULL;
    return nod;
}
MinHeap *createHeap(int maxHeapSize)
{
    MinHeap *heap = malloc(sizeof(MinHeap));
    heap->size = 0;
    heap->maxHeapSize = maxHeapSize;
    heap->elem = malloc(maxHeapSize * sizeof(satelit *));
    return heap;
}
int getRightChild(int i)
{
    return 2 * i + 2;
}
int getLeftChild(int i)
{
    return 2 * i + 1;
}
int getParent(int i)
{
    return (i - 1) / 2;
}
void siftDown(MinHeap *heap, int idx)
{
    int min = idx;
    int left = getLeftChild(idx);
    int right = getRightChild(idx);
    if (left < heap->size)
    {
        if (heap->elem[left]->frecventa < heap->elem[min]->frecventa)
            min = left;
        else if (heap->elem[left]->frecventa == heap->elem[min]->frecventa)
            if (strcmp(heap->elem[left]->nume, heap->elem[min]->nume) < 0)
                min = left;
    }
    if (right < heap->size)
    {
        if (heap->elem[right]->frecventa < heap->elem[min]->frecventa)
            min = right;
        else if (heap->elem[right]->frecventa == heap->elem[min]->frecventa)
            if (strcmp(heap->elem[right]->nume, heap->elem[min]->nume) < 0)
                min = right;
    }
    satelit aux;
    if (min != idx)
    {
        aux = heap->elem[idx];
        heap->elem[idx] = heap->elem[min];
        heap->elem[min] = aux;
        siftDown(heap, min);
    }
}
void siftUp(MinHeap *heap, int idx)
{
    int parent;
    satelit aux;
    while (idx > 0)
    {
        parent = getParent(idx);
        if (heap->elem[idx]->frecventa < heap->elem[parent]->frecventa)
        {
            aux = heap->elem[idx];
            heap->elem[idx] = heap->elem[parent];
            heap->elem[parent] = aux;
            idx = parent;
        }
        else if (heap->elem[idx]->frecventa == heap->elem[parent]->frecventa)
        {
            if (strcmp(heap->elem[idx]->nume, heap->elem[parent]->nume) < 0)
            {
                aux = heap->elem[idx];
                heap->elem[idx] = heap->elem[parent];
                heap->elem[parent] = aux;
                idx = parent;
            }
            else
                break;
        }
        else
            break;
    }
}
void insert(MinHeap *heap, satelit nod)
{
    if (heap->size == heap->maxHeapSize)
    {
        heap->maxHeapSize *= 2;
        heap->elem = realloc(heap->elem, heap->maxHeapSize * sizeof(satelit *));
    }
    heap->elem[heap->size] = nod;
    int idx;
    idx = heap->size;
    heap->size++;
    siftUp(heap, idx);
}
satelit extractMin(MinHeap *heap)
{
    if (heap->size <= 0)
        return NULL;
    satelit min = heap->elem[0];
    heap->elem[0] = heap->elem[heap->size - 1];
    heap->size--;
    if (heap->size > 0)
        siftDown(heap, 0);
    return min;
}
int getHeight(satelit radacina)
{
    if (radacina == NULL)
        return 0;
    int leftHeight = getHeight(radacina->left);
    int rightHeight = getHeight(radacina->right);
    if (leftHeight > rightHeight)
        return (leftHeight + 1);
    return (rightHeight + 1);
}
void afisareLaUnNivel(satelit radacina, int nivel, FILE *fout)
{
    if (radacina == NULL)
        return;
    if (nivel == 1)
        fprintf(fout, "%d-%s ", radacina->frecventa, radacina->nume);
    else if (nivel > 1)
    {
        afisareLaUnNivel(radacina->left, nivel - 1, fout);
        afisareLaUnNivel(radacina->right, nivel - 1, fout);
    }
}
void afisarePeNivele(satelit radacina, FILE *fout)
{
    int height = getHeight(radacina);
    for (int i = 1; i <= height; i++)
    {
        afisareLaUnNivel(radacina, i, fout);
        fprintf(fout, "\n");
    }
}
void freeTree(satelit radacina)
{
    if (radacina == NULL)
        return;
    freeTree(radacina->left);
    freeTree(radacina->right);
    free(radacina);
}
satelit cerinta1(FILE *fin)
{
    int nr;
    fscanf(fin, "%d", &nr);
    satelit *sateliti = malloc(nr * sizeof(struct satelit *));
    int frecventa;
    char nume[16];
    for (int i = 0; i < nr; i++)
    {
        fscanf(fin, "%d %s", &frecventa, nume);
        sateliti[i] = createNode(frecventa, nume);
    }
    satelit radacina;
    satelit aux, left, right, parent;
    if (nr == 1)
        radacina = sateliti[0];
    else
    {
        MinHeap *heap = createHeap(nr);
        for (int i = 0; i < nr; i++)
            heap->elem[i] = sateliti[i];
        heap->size = nr;
        for (int i = (nr / 2) - 1; i >= 0; i--)
            siftDown(heap, i);
        while (heap->size > 1)
        {
            left = extractMin(heap);
            right = extractMin(heap);
            if (left->frecventa == right->frecventa)
                if (strcmp(left->nume, right->nume) > 0)
                {
                    aux = left;
                    left = right;
                    right = aux;
                }
            char numeParent[700] = {0};
            strcat(numeParent, left->nume);
            strcat(numeParent, right->nume);
            parent = createNode(left->frecventa + right->frecventa, numeParent);
            parent->left = left;
            parent->right = right;
            insert(heap, parent);
        }
        radacina = extractMin(heap);
        free(heap->elem);
        free(heap);
    }
    free(sateliti);
    return radacina;
}
void cerinta2(FILE *fin, FILE *fout)
{
    satelit radacina = cerinta1(fin);
    int nrCodif;
    fscanf(fin, "%d", &nrCodif);
    char codificare[1001];
    for (int i = 0; i < nrCodif; i++)
    {
        fscanf(fin, "%s", codificare);
        satelit crt = radacina;
        int j = 0, lungime = strlen(codificare), primul = 1;
        while (j < lungime)
        {
            while (j < lungime && (crt->left != NULL || crt->right != NULL))
            {
                if (codificare[j] == '0')
                    crt = crt->left;
                else
                    crt = crt->right;
                j++;
            }
            if (crt->left == NULL && crt->right == NULL)
            {
                if (primul == 0)
                    fprintf(fout, " ");
                fprintf(fout, "%s", crt->nume);
                primul = 0;
                crt = radacina;
            }
        }
        fprintf(fout, "\n");
    }
    freeTree(radacina);
}
int cautareDupaNume(satelit radacina, char nume[])
{
    if (radacina == NULL)
        return 0;
    if (radacina->left == NULL && radacina->right == NULL)
        if (strcmp(radacina->nume, nume) == 0)
            return 1;
        else
            return 0;
    int left = cautareDupaNume(radacina->left, nume);
    int right = cautareDupaNume(radacina->right, nume);
    if (left == 1 || right == 1)
        return 1;
}
void cerinta3(FILE *fin, FILE *fout)
{
    satelit radacina = cerinta1(fin);
    int nr;
    fscanf(fin, "%d", &nr);
    char nume[16];
    satelit crt;
    for (int i = 0; i < nr; i++)
    {
        fscanf(fin, "%s", nume);
        crt = radacina;
        while (crt->left != NULL || crt->right != NULL)
        {
            if (cautareDupaNume(crt->left, nume) != 0)
            {
                fprintf(fout, "0");
                crt = crt->left;
            }
            else
            {
                fprintf(fout, "1");
                crt = crt->right;
            }
        }
    }
    fprintf(fout, "\n");
    freeTree(radacina);
}
void cerinta4(FILE *fin, FILE *fout)
{
    satelit radacina = cerinta1(fin);
    int nr;
    char nume_sateliti[100][16];
    fscanf(fin, "%d", &nr);
    for (int i = 0; i < nr; i++)
        fscanf(fin, "%s", nume_sateliti[i]);
    satelit crt = radacina;
    int toti_se_afla_in_stanga;
    int toti_se_afla_in_dreapta;
    while (crt->left != NULL || crt->right != NULL)
    {
        toti_se_afla_in_dreapta = 1;
        toti_se_afla_in_stanga = 1;
        for (int i = 0; i < nr; i++)
        {
            if (cautareDupaNume(crt->left, nume_sateliti[i]) == 0)
                toti_se_afla_in_stanga = 0;
            if (cautareDupaNume(crt->right, nume_sateliti[i]) == 0)
                toti_se_afla_in_dreapta = 0;
        }
        if (toti_se_afla_in_stanga != 0)
            crt = crt->left;
        else if (toti_se_afla_in_dreapta != 0)
            crt = crt->right;
        else
            break;
    }
    fprintf(fout, "%s\n", crt->nume);
    freeTree(radacina);
}
int main(int argc, char *argv[])
{
    FILE *fin = fopen(argv[2], "r");
    FILE *fout = fopen(argv[3], "w");
    satelit radacina;
    if (strcmp(argv[1], "-c1") == 0)
    {
        radacina = cerinta1(fin);
        afisarePeNivele(radacina, fout);
        freeTree(radacina);
    }
    if (strcmp(argv[1], "-c2") == 0)
    {
        cerinta2(fin, fout);
    }
    if (strcmp(argv[1], "-c3") == 0)
    {
        cerinta3(fin, fout);
    }
    if (strcmp(argv[1], "-c4") == 0)
    {
        cerinta4(fin, fout);
    }
    if (strcmp(argv[1], "-c5") == 0)
    {
    }
    fclose(fin);
    fclose(fout);
}