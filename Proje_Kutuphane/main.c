/**
* @file Proje_Kutuphane
* @description Kategori ve Kitap yönetim sistemi
* @assignment 1. Ödev
* @date 17.12.2025
* @author Eren Zor eren.zor@stu.fsm.edu.tr
*/

#include "Proje1.h"

int main(){
    Kategori *kategoriDizisi = NULL;
    int kategoriSayisi = 0;

    DosyadanDiziyeAktar(&kategoriDizisi, &kategoriSayisi);

    TumKategorileriYazdir(kategoriDizisi, kategoriSayisi);

    DiziyiDosyayaYaz(kategoriDizisi, kategoriSayisi);

    //dinamik bellekleri iade et
    for (int i = 0; i < kategoriSayisi; i++){

        //kitapların içindeki char*
        for (int j = 0; j < kategoriDizisi[i].kitapSayisi; j++){
        free(kategoriDizisi[i].kategoriKitaplar[j].kitapAdi);
        free(kategoriDizisi[i].kategoriKitaplar[j].yazar);
        }

        //kitap dizisi
        free(kategoriDizisi[i].kategoriKitaplar);

        //kategori adı
        free(kategoriDizisi[i].kategoriAdi);
    }

    //kategori dizisi
    free(kategoriDizisi);

    return 0;
}