#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

int matris_yazdir();
int yeni_satir();
int patlama(int a,int b);
int yercekimi();
int oyun_bitti();
int ekran_sil();
int bekle(int sure);

char oyun_matrisi[20][20];
int N,M;
int patlak,yerdegistirme,bitti = 0;


int main(){

    int i,j;
    char semboller[] = {'*', '/', '+', '%', 'O'};
    int rastgele_karakter ;
    int karakter_sayisi = 5;
    int oyun_modu;
    int secenek = 3;
    int dolu_satir,degisim1satir,degisim1sutun,degisim2satir,degisim2sutun,patlama1,patlama2;
    char gecici_karakter;
    

    srand(time(NULL));
    printf("***********************************\n");
    printf("Panel De Pon Oyununa Hos geldiniz! \n");
    printf("***********************************\n");

    bekle(3);
    ekran_sil();
    bekle(1);
    printf("Baslamak icin N ve M degerleri giriniz (Max 20): ");
    scanf("%d %d",&N,&M);
    bekle(1);
    if(N <= 0 || M <= 0 || N > 20 || M > 20){
        printf("Lutfen gecerli degerler giriniz!");
        printf("\n");
    }

    else{

        printf("Oyun modu seciniz(Oyun modu icin 1, kontrol modu icin 2 giriniz): ");
        scanf("%d",&oyun_modu);

        bekle(1);
        
        if(oyun_modu != 1 && oyun_modu != 2){ //oyun modu kontrolu
            printf("Gecerli deger giriniz!");
            printf("\n");
            bekle(2);
        }

        else{

            for(i=0;i<N;i++){
                for(j=0;j<M;j++){
                    oyun_matrisi[i][j] = ' ';
                }
            }

            

                if(oyun_modu == 1){

                    

                    for(i=N/2;i<N;i++){ 
                        for(j=0;j<M;j++){                                       // rastgele bir liste olusumu
                            rastgele_karakter = rand() % karakter_sayisi;  
                            oyun_matrisi[i][j] = semboller[rastgele_karakter];
                        }
                    }

                    while(bitti == 0 && secenek != 0){ // oyunun bitip bitmedigi kontrolu

                        ekran_sil();
                        matris_yazdir();

                        printf("\n\n------------------------------------------");
                        printf("\n");
                        printf("Toplam yer degisikligi: %d\n",yerdegistirme);
                        printf("Toplam patlatilan element: %d\n",patlak);

                        printf("\n\n");
                        printf("Yer degistirme icin 1, Patlama icin 2, cikmak icin 0 giriniz. ");
                        scanf("%d",&secenek);

                        if(secenek == 1){

                            printf("Yer degistermek istediginiz ardisik degerleri giriniz (ornek 7 5 7 6): ");
                            scanf("%d %d %d %d",&degisim1satir,&degisim1sutun,&degisim2satir,&degisim2sutun);

                            if(degisim1satir > N || degisim1satir < 1 || degisim2satir > N || degisim2satir < 1 || degisim1sutun > M || degisim1sutun < 1 || degisim2sutun > M || degisim2sutun < 1){
                                printf("Gecerli deger giriniz!");
                                printf("\n");                               //yer degistirilmek istenen degerlerin kontrolu
                                bekle(2);
                            }

                            else{

                                if(abs(degisim1satir-degisim2satir)+abs(degisim2sutun - degisim1sutun)==1){ // ardisiklik kontrolu

                                degisim1satir--; 
                                degisim1sutun--;
                                degisim2satir--;
                                degisim2sutun--;

                                char temp = oyun_matrisi[degisim1satir][degisim1sutun];
                                oyun_matrisi[degisim1satir][degisim1sutun] = oyun_matrisi[degisim2satir][degisim2sutun];
                                oyun_matrisi[degisim2satir][degisim2sutun] = temp;

                                yercekimi();
                                ekran_sil();
                                matris_yazdir();
                                bekle(2);
                            
                                yeni_satir();
                                yerdegistirme++;
                            }

                            else{
                                printf("Lutfen sadece ARDISIK degerler giriniz!");
                                bekle(2);
                            }
                            }

                            

                            oyun_bitti();
                            
                        }

                        else if(secenek == 2){
                            printf("Patlatmak istediginiz koordinatlar (ornek 4 5): ");
                            scanf("%d %d",&patlama1,&patlama2);

                            if(patlama1 > N || patlama1 < 1 || patlama2 > M || patlama2 < 1){ // patlatilmak istenen degerlerin kontrolu
                                printf("Gecerli deger giriniz!\n");
                                bekle(2);}

                            else{
                                patlama1--; patlama2--;

                                patlama(patlama1,patlama2);
                                yercekimi();

                                ekran_sil();
                                matris_yazdir();
                                bekle(2);
                            }

                            oyun_bitti();
                            
                        }
                        
                        printf("Toplam yer degisikligi: %d\n",yerdegistirme);
                        printf("Toplam patlatilan element: %d",patlak);

                    }
                    ekran_sil();

                }

                else{

                    printf("Lutfen degerleri giriniz.\n ");
                    for(i=N/2;i<N;i++){
                        for(j=0;j<M;j++){
                            printf("[%d][%d]: ",i+1,j+1);
                            scanf(" %c",&gecici_karakter);
                            if(gecici_karakter == '*' || gecici_karakter == '/' || gecici_karakter == '+' || gecici_karakter == '%' || gecici_karakter == 'O'){ // karakter kontrolu
                                oyun_matrisi[i][j] = gecici_karakter;
                            }
                            else{
                                printf("Lutfen gecerli bir sembol giriniz!");
                                printf("\n");
                                j--;
                            }
                        }
                    }

                    ekran_sil();

                    while(bitti == 0 && secenek != 0){

                        matris_yazdir();

                        printf("\n\n");
                        printf("Yer degistirme icin 1, Patlama icin 2, cikmak icin 0 giriniz. ");
                        scanf("%d",&secenek);

                        if(secenek == 1){

                            printf("Yer degistermek istediginiz ardisik degerleri giriniz (ornek 7 5 7 6): ");
                            scanf("%d %d %d %d",&degisim1satir,&degisim1sutun,&degisim2satir,&degisim2sutun);

                            if(degisim1satir > N || degisim1satir < 1 || degisim2satir > N || degisim2satir < 1 || degisim1sutun > M || degisim1sutun < 1 || degisim2sutun > M || degisim2sutun < 1){
                                printf("Gecerli deger giriniz!");
                                printf("\n");                       // yer degistirilmek istenen degerler kontrolu
                                bekle(2);
                            }

                            else{

                                if(abs(degisim1satir-degisim2satir)+abs(degisim2sutun - degisim1sutun)==1){ // ardisiklik kontrolu

                                    degisim1satir--; 
                                    degisim1sutun--;
                                    degisim2satir--;
                                    degisim2sutun--;

                                    char temp = oyun_matrisi[degisim1satir][degisim1sutun];
                                    oyun_matrisi[degisim1satir][degisim1sutun] = oyun_matrisi[degisim2satir][degisim2sutun];
                                    oyun_matrisi[degisim2satir][degisim2sutun] = temp;

                                    yercekimi();
                                    ekran_sil();
                                    matris_yazdir();
                                    bekle(2);
                            
                                    yeni_satir();
                                    yerdegistirme++;
                            }

                                else{
                                    printf("Lutfen sadece ARDISIK degerler giriniz!");
                                    bekle(2);
                            }
                            }

                            
                            
                        }

                        else if(secenek == 2){
                            printf("Patlatmak istediginiz koordinatlar (ornek 4 5): ");
                            scanf("%d %d",&patlama1,&patlama2);

                            if(patlama1 > N || patlama1 < 1 || patlama2 > M || patlama2 < 1){ // patlatilmak istenen degerler kontrolu
                                printf("Gecerli deger giriniz!\n");
                                bekle(2);}

                            else{
                                patlama1--; patlama2--;

                                patlama(patlama1,patlama2);
                                yercekimi();

                                ekran_sil();
                                matris_yazdir();
                                bekle(2);
                            }
                            
                            oyun_bitti();
                        }

                        
                        
                        printf("Toplam yer degisikligi: %d\n",yerdegistirme);
                        printf("Toplam patlatilan element: %d",patlak);

                    }

                    

                }

                
            
        } // 2. else bitis

        if(oyun_modu == 1 || oyun_modu == 2){
            matris_yazdir();
            printf("\n\n");
            printf("-----------------------------");
            printf("\n");
            printf("Toplam yer degisikligi: %d\n",yerdegistirme);
            printf("Toplam patlatilan element: %d\n",patlak);
            printf("-----------------------------");
            printf("\n");
        }
        
    } // 1. else bitis

    
    
    printf("Oyun sonlandi.");

    bekle(5);

        
    
    return 0;
}

int matris_yazdir(){
    int i, j;

    printf("\n     "); 
    for (j = 0; j < M; j++) {
        printf("%2d  ", j + 1); 
    }
    printf("\n");

    printf("     "); 
    for (j = 0; j < M; j++) {
        printf("-__-"); 
    }
    printf("\n");

    for (i = 0; i < N; i++) {
        
        
        printf(" %2d |", i + 1); 

       
        for (j = 0; j < M; j++) {
            printf(" %c |", oyun_matrisi[i][j]);
        }
        
        printf("\n"); 
    }

    printf("     "); 
    for (j = 0; j < M; j++) {
        printf("_--_"); 
    }

    printf("\n");

    return 0;
}

int yeni_satir(){

    int i,j;
    char semboller[] = {'*', '/', '+', '%', 'O'};
    int rastgele_karakter ;
    int karakter_sayisi = 5;

    for(i=0;i<N-1;i++){
        for(j=0;j<M;j++){
            oyun_matrisi[i][j] = oyun_matrisi[i+1][j];
        }
    }

    for(j=0;j<M;j++){
        rastgele_karakter = rand() % karakter_sayisi;
        oyun_matrisi[N-1][j] = semboller[rastgele_karakter];
    }
    return 0;
}

int patlama(int a,int b){

    if (a < 0 || a >= N || b < 0 || b >= M) {
        return 0;}

    if (oyun_matrisi[a][b] == ' ') {
        return 0;}
    
    char hedef = oyun_matrisi[a][b];
    int yatay = 0;
    int dikey = 0;
    int j = b;
    int i = a;

    while( j < M && oyun_matrisi[a][j] == hedef){
        yatay++;
        j++;
    }

    while( i<N && oyun_matrisi[i][b] == hedef){
        dikey++;
        i++;
    }

    if(dikey < 3) dikey = 0;
    if(yatay < 3) yatay = 0;

    if(yatay >= dikey){
        for(i = 0; i<yatay;i++){
            oyun_matrisi[a][b+i] = ' ';
        }
        patlak += yatay;
    }

    else{
        for(i = 0;i<dikey;i++){
            oyun_matrisi[a+i][b] = ' ';
        }
        patlak += dikey;
    }

    return 0;
}

int yercekimi(){

    int i,j;
    for(j = 0;j<M;j++){
        char temp[20];
        int sayac = 0;
        for(i=N-1;i>=0;i--){
            if(oyun_matrisi[i][j] != ' '){
                temp[sayac] = oyun_matrisi[i][j];
                sayac++;
            }
        }

        for(i=0;i<N;i++){
            oyun_matrisi[i][j] = ' ';
        }

        int konum = N-1;

        for(i=0;i<sayac;i++){
            oyun_matrisi[konum][j] = temp[i];
            konum--;
        }

    }
    return 0;
}

int oyun_bitti(){

    int i,j;
    for(j=0;j<M;j++){
        if(oyun_matrisi[0][j] != ' '){
            bitti = 1;
        }
    }

    return 0;
}

int ekran_sil(){

    system("cls");
    return 0;
}

int bekle(int sure){
    Sleep(sure*1000);
    return 0;
}