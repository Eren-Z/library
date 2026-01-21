/**
* @file Proje_Kutuphane
* @description Kategori ve Kitap yönetim sistemi
* @assignment 1. Ödev
* @date 17.12.2025
* @author Eren Zor eren.zor@stu.fsm.edu.tr
*/

#include "Proje1.h"

Kategori KategoriOlustur(char *ad, unsigned short kod){
    Kategori k;

    //strlen(ad)+1 çünkü \0 var
    k.kategoriAdi = (char*)malloc(strlen(ad)+1);
    if(k.kategoriAdi!=NULL){
        strcpy(k.kategoriAdi, ad);
    }

    k.kategoriKodu = kod;
    k.kitapSayisi=0;
    //realloc çalışıyo mu diye test etmek için textlerdeki miktardan daha az bir sayı koydum
    k.kapasite=2;

    k.kategoriKitaplar = (Kitap *)malloc(k.kapasite*sizeof(Kitap));

    return k;
}

Kitap KitapOlustur(char *ad, char *yazar, unsigned short kod, float fiyat, int yil){
    Kitap kitap;

    kitap.kitapAdi = (char*)malloc(strlen(ad)+1);
    if(kitap.kitapAdi!=NULL){
        strcpy(kitap.kitapAdi, ad);
    }

    kitap.yazar = (char*)malloc(strlen(yazar)+1);
    if(kitap.yazar!=NULL){
        strcpy(kitap.yazar, yazar);
    }

    kitap.kategoriKodu=kod;
    kitap.fiyat=fiyat;
    kitap.basimYili=yil;

    return kitap;
}

//burada kategoriSayisi'nın pointer olmasına gerek yok gibi ama pdf'te pointer yazıyor
void KitapEkle(Kategori *kategoriDizi, int *kategoriSayisi, Kitap yeniKitap){

    for (size_t i = 0; i < *kategoriSayisi; i++){

        if(kategoriDizi[i].kategoriKodu==yeniKitap.kategoriKodu){

            if(kategoriDizi[i].kitapSayisi==kategoriDizi[i].kapasite){

                kategoriDizi[i].kapasite*=2;

                //kategoriKitaplar dizisinin yerini yeni kapasite ile oranla büyütüyorum
                Kitap *yeniDizi = (Kitap*)realloc(kategoriDizi[i].kategoriKitaplar, kategoriDizi[i].kapasite*sizeof(Kitap));
                //realloc'ta hata olursa diye null mu değil mi diye kontrol ediyorum null ise ekleme yapmıyorum
                if(yeniDizi==NULL){
                    return;
                }

                kategoriDizi[i].kategoriKitaplar = yeniDizi;
            }
            kategoriDizi[i].kategoriKitaplar[kategoriDizi[i].kitapSayisi] = yeniKitap;
            kategoriDizi[i].kitapSayisi++;
            return;
        }

    }
    
}

void KitapBilgileriniYazdir(Kitap *kitap){
    printf("Kitap Adi     : %s\n", (*kitap).kitapAdi);
    printf("Yazar         : %s\n", (*kitap).yazar);
    printf("Kategori Kodu : %hu\n", (*kitap).kategoriKodu);
    printf("Fiyat         : %f TL\n", (*kitap).fiyat);
    printf("Basim Yili    : %d\n\n", (*kitap).basimYili);
}

void KategoriBilgileriniYazdir(Kategori *kategori){
    printf("\n-----------------------");
    printf("\nKategori Adi  : %s\n", (*kategori).kategoriAdi);
    printf("Kategori Kodu : %hu\n", (*kategori).kategoriKodu);
    printf("Kitap Sayisi  : %d\n", (*kategori).kitapSayisi);
    printf("Ortalama fiyat: %f\n", FiyatOrtalamasiHesapla(kategori));
    printf("---------------\n\n");
}

void TumKategorileriYazdir(Kategori *kategoriDizi, int kategoriSayisi){
    //2 for loop kategorileri ve içindeki kitapları dönüyor
    for (size_t i = 0; i < kategoriSayisi; i++){

        KategoriBilgileriniYazdir(&kategoriDizi[i]);

        for (size_t j = 0; j < kategoriDizi[i].kitapSayisi; j++){

            KitapBilgileriniYazdir(&kategoriDizi[i].kategoriKitaplar[j]);
        }
        
    }
    
}

float FiyatOrtalamasiHesapla(Kategori *kategori){
    if((*kategori).kitapSayisi==0){
        return 0;
    }
    float toplamFiyat=0;
    for (size_t i = 0; i < (*kategori).kitapSayisi; i++){
        toplamFiyat+=(*kategori).kategoriKitaplar[i].fiyat;
    }

    return toplamFiyat / (*kategori).kitapSayisi;
}

void OrtalamaUstuKitaplariListele(Kategori *kategori){
    float ortalama = FiyatOrtalamasiHesapla(kategori);
    printf("\n%s kategorisinde ortalama üstü kitaplar (Ortalama: %f TL):\n", (*kategori).kategoriAdi, ortalama);

    for (size_t i = 0; i < (*kategori).kitapSayisi; i++){
        if((*kategori).kategoriKitaplar[i].fiyat>ortalama){
            KitapBilgileriniYazdir(&(*kategori).kategoriKitaplar[i]);
        }        
    }
    
}

void EnPahaliKitaplariYazdir(Kategori *kategoriDizi, int kategoriSayisi){
    printf("\nHer Kategorinin En Pahali Kitabi\n");

    for (size_t i = 0; i < kategoriSayisi; i++){
        //kategori boş ise bir i'yi artırıp bir sonraki kategoriye geçiyorum
        if(kategoriDizi[i].kitapSayisi==0){
            continue;
        }
        int enPahaliIndex = 0;

        for (size_t j = 0; j < kategoriDizi[i].kitapSayisi; j++){
            if(kategoriDizi[i].kategoriKitaplar[j].fiyat>kategoriDizi[i].kategoriKitaplar[enPahaliIndex].fiyat){
                enPahaliIndex = j;
            }
        }
        printf("\nKategori: %s", kategoriDizi[i].kategoriAdi);
        KitapBilgileriniYazdir(&kategoriDizi[i].kategoriKitaplar[enPahaliIndex]);
        
    }
    
}

void EskiKitapFiyatGuncelle(Kategori *kategoriDizi, int kategoriSayisi, int yil, float yeniFiyat){
    for (size_t i = 0; i < kategoriSayisi; i++){
        for (size_t j = 0; j < kategoriDizi[i].kitapSayisi; j++){
            if(kategoriDizi[i].kategoriKitaplar[j].basimYili<yil){
                kategoriDizi[i].kategoriKitaplar[j].fiyat=yeniFiyat;
            }
        }
        
    }
    
}

void DiziyiDosyayaYaz(Kategori *kategoriDizi, int kategoriSayisi){
    FILE *fktg = fopen("kategoriler.txt", "w");
    FILE *fktp = fopen("kitaplar.txt", "w");

    if(fktg==NULL || fktp==NULL){
        return;
    }

    //kategoriler yazdırılıyor
    for (size_t i = 0; i < kategoriSayisi; i++){
        fprintf(fktg, "%s, %hu\n", kategoriDizi[i].kategoriAdi, kategoriDizi[i].kategoriKodu);
    }
    
    //kitaplar yazdırılıyor
    for (size_t i = 0; i < kategoriSayisi; i++){
        for (size_t j = 0; j < kategoriDizi[i].kitapSayisi; j++){
            Kitap *k = &kategoriDizi[i].kategoriKitaplar[j];
            fprintf(fktp, "%s, %s, %hu, %f, %d\n", (*k).kitapAdi, (*k).yazar, (*k).kategoriKodu, (*k).fiyat, (*k).basimYili);
        }
        
    }
    fclose(fktg);
    fclose(fktp);
}

void DosyadanDiziyeAktar(Kategori **kategoriDiziPtr, int *kategoriSayisiPtr){
    FILE *fktg = fopen("kategoriler.txt", "r");
    FILE *fktp = fopen("kitaplar.txt", "r");

    *kategoriDiziPtr = NULL;
    *kategoriSayisiPtr = 0;

    char kategoriAdi[31];
    unsigned short int kategoriKodu;

    //kategorileri okuyor
    if(fktg!=NULL){
        //baştaki boşluk whitespaceleri yokediyor. %[..] -> string okunur. [^,] -> virgül görene kadar, en fazla 30 karakter. **** == 2 çünkü fscanf başarıyla okunan değişken sayısını döndürüyor
        while(fscanf(fktg, " %30[^,], %hu\n", kategoriAdi, &kategoriKodu) == 2){
            // *kategoriSayisiPtr +1 çünkü yeni bi kategori ekleyeceğim için bu anki sayıya bir ekleyip belleği ona göre büyüttüm
            *kategoriDiziPtr= (Kategori*)realloc(*kategoriDiziPtr, (*kategoriSayisiPtr + 1)*sizeof(Kategori)); 
            (*kategoriDiziPtr)[*kategoriSayisiPtr]= KategoriOlustur(kategoriAdi, kategoriKodu);

            (*kategoriSayisiPtr)++;
        }
        fclose(fktg);
    }

    //kitapları okuyor
    if(fktp!=NULL){

        char kitapAdi[51];
        char yazar[41];
        unsigned short kod;
        float fiyat;
        int yil;

        while (fscanf(fktp, " %50[^,], %40[^,], %hu, %f, %d\n", kitapAdi, yazar, &kod, &fiyat, &yil) == 5){

            Kitap yeniKitap= KitapOlustur(kitapAdi, yazar, kod, fiyat, yil);
            //burada *kategoriSayisiPtr yazdım int* beklerken int aldı, düzelttim
            KitapEkle(*kategoriDiziPtr, kategoriSayisiPtr, yeniKitap);
        }
        fclose(fktp);
    }
}