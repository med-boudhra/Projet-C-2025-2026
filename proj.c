#include <stdlib.h>
#include <stdio.h>
#include <locale.h>
#define MAX_VEHICLES 100  // varabaible global pour le nombre de vehicule max dans un tableau

typedef struct vehicule
{
    char mat[20];
    char marque[20];
    int anne;
    double prix;
    int nbj;
    double cout;
} vehicule;

vehicule fonct_saisie_vehicule()
{
    vehicule v;
    printf("Entrer l'immatriculation : ");
    scanf("%s", v.mat);
    printf("Entrer la marque : ");
    scanf("%s", v.marque);
    printf("Entrer l'annee de mise en service : ");
    scanf("%d", &v.anne);

    do
    {
        printf("Entrer le prix de location par jour : ");
        scanf("%lf", &v.prix);
    } while (v.prix < 0);

    do
    {
        printf("Entrer le nombre de jours loués : ");
        scanf("%d", &v.nbj);
    } while ((v.nbj < 0) || (v.nbj > 365));

    do
    {
        printf("Entrer le coût annuel de maintenance : ");
        scanf("%lf", &v.cout);
    } while (v.cout < 0);

    return v;
}

void Saisie_Vehicules(vehicule t[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("Donner l'info de Vehicule %d: \n", i + 1);
        t[i] = fonct_saisie_vehicule();
    }
}

double Revenu_Vehicule(vehicule v)
{
    return v.prix * v.nbj;
}

double Benefice_Vehicule(vehicule v)
{
    double revenu = Revenu_Vehicule(v);
    return revenu - v.cout;
}

void Calcul_Benefices(vehicule tab[], double B[], int n)
{
    for (int i = 0; i < n; i++)
    {
        B[i] = Benefice_Vehicule(tab[i]);
    }
}

double Benefice_Total(double B[], int n)
{
    double total = 0;
    for (int i = 0; i < n; i++)
    {
        total += B[i];
    }
    return total;
}
void tri_tab(vehicule tab[], double B[],int n)
{
	vehicule aux;
	for(int i=0;i<n;i++)
      {
      	for(int j=i;j<n;j++)
      	{
      		if(B[i]<B[j])
      		{
      			aux=tab[i];
      			tab[i]=tab[j];
      			tab[j]=aux;
			}
		}
	}
}
void Analyse_Performance(vehicule tab[], double B[], int n)
{
    int meilleur = 0;
    int mauvais = 0;
    int aux;
    tri_tab(tab,B,n);
    for (int i = 1; i < n; i++)
    {
        if (B[i] > B[meilleur]){
             meilleur = i;
        }
        else if (B[i] < B[mauvais]){
             mauvais = i;
           }
    }

    printf("Vehicule le plus rentable : %s de marque %s\n", tab[meilleur].mat, tab[meilleur].marque);
    printf("Benefice annuel : %.2f dinars\n", B[meilleur]);
    printf("Vehicule le moins rentable : %s de marque %s\n", tab[mauvais].mat, tab[mauvais].marque);

}

int main()
{
    setlocale(LC_ALL, ""); //les caracter spec
    int n;
    printf("Combien de vehicules (maximum %d) ? ", MAX_VEHICLES);
    scanf("%d", &n);

    if (n > MAX_VEHICLES) {
        printf("Le nombre maximum de vehicules est %d.\n", MAX_VEHICLES);
        return 1;  // Nraj3ou 1 5tr Succes yanny 0 w error ay 7ajja apart el zero
    }

    vehicule tab[MAX_VEHICLES];
    double B[MAX_VEHICLES];

    Saisie_Vehicules(tab, n);
    Calcul_Benefices(tab, B, n);

    double total_benefice = Benefice_Total(B, n);
    printf("Benefice total : %.2f dinars\n", total_benefice);

    Analyse_Performance(tab, B, n);
    for (int i = 0; i < n; i++){
        printf("Vehicule mat: %s de marque %s de prix :%f\n", tab[i].mat, tab[i].marque,tab[i].prix);
    }


    return 0;




}
