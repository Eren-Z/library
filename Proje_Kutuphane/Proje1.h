/**
* @file Proje_Kutuphane
* @description Kategori ve Kitap yönetim sistemi
* @assignment 1. Ödev
* @date 17.12.2025
* @author Eren Zor eren.zor@stu.fsm.edu.tr
*/

#ifndef PROJE1_H
#define PROJE1_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *kitapAdi;
    char *yazar;
    unsigned short int kategoriKodu;
    float fiyat;
    int basimYili;
} Kitap;

typedef struct {
    char *kategoriAdi;
    unsigned short int kategoriKodu;
    Kitap *kategoriKitaplar;
    int kitapSayisi;
    int kapasite;
} Kategori;

//yapı oluşturma ve bellek ayırma
Kategori KategoriOlustur(char *ad, unsigned short kod);
Kitap KitapOlustur(char *ad, char *yazar, unsigned short kod, float fiyat, int yil);

//dizi yönetimi
void KitapEkle(Kategori *kategoriDizi, int *kategoriSayisi, Kitap yeniKitap);

//bilgi görüntüleme
void KitapBilgileriniYazdir(Kitap *kitap);
void KategoriBilgileriniYazdir(Kategori *kategori);
void TumKategorileriYazdir(Kategori *kategoriDizi, int kategoriSayisi);


//istatistik ve sorgulama
float FiyatOrtalamasiHesapla(Kategori *kategori);
void OrtalamaUstuKitaplariListele(Kategori *kategori);
void EnPahaliKitaplariYazdir(Kategori *kategoriDizi, int kategoriSayisi);
void EskiKitapFiyatGuncelle(Kategori *kategoriDizi, int kategoriSayisi, int yil, float yeniFiyat);

//dosyalama işlemleri
void DiziyiDosyayaYaz(Kategori *kategoriDizi, int kategoriSayisi);
void DosyadanDiziyeAktar(Kategori **kategoriDiziPtr, int *kategoriSayisiPtr);

#endif