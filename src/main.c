/*
 * ======================================================================================
 * File: main.c
 * Project: Skippity Console Game
 * Author: Gürsel Uyanık
 * GitHub: https://github.com/1Gursel8
 *
 * Description:
 * A fully functional console-based implementation of the Skippity board game in C.
 * Features include dynamic board generation, Player vs Player (PvP) and 
 * Player vs Computer (PvE) modes, save/load system, and colorful ANSI interface.
 * ======================================================================================
 */

#include <stdio.h> // Kullanılacak kütüphaneler ekleme
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define BLACK "\033[0;30m" // Oyun Tahtasını ekrana yazdırırken renkli yazdırmak için kullanılacak renk kodlarını define ile tanımlama
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define PURPLE "\033[0;35m"
#define RESET "\033[0m"

typedef struct{
    char tasRengi; // Taşların renk (A, B, C, D veya E) bilgisini tutar.
    int tasSayisi; // Taşların sayı bilgisini tutar.
}tas; // Oyundaki taşların bilgileri için kullanılacak struct

typedef struct{
    char isim[10]; // Oyuncunun isim bilgisini char dizisinde tutar.
    int puan; // Oyuncunun puan (Kaç tane beşli taşı var) bilgisini tutar.
    int fazlaTas; // Oyuncunun puana dahil olmayan taş bilgisini tutar.
    tas tasA; // Oyuncuların elindeki farklı taşların sayısı tutmak için tas değişkeni türünde 5 tane bilgi tanımlanır.
    tas tasB;
    tas tasC;
    tas tasD;
    tas tasE;
}oyuncu; // Oyundaki oyuncuların verilerini tutan struct

char ** oyunTahtasiOlustur(int); // Oyun tahtası oluşturmak için kullanılacak fonksiyon, ön tanımı

void oyunTahtasiYazdir(int ,char**, oyuncu, oyuncu); // Oyun tahtasını ekrana yazdırmak için fonksiyon, ön tanımı

void skorTablosuYazdir(oyuncu, oyuncu); // Skor tablosunu ekrana yazdırmak için fonksiyon, ön tanımı

void oyunTahtasiKopyala(int, char**, char**); // Oyun tahtasının ilk ve son hâlini kopyalamak için fonksiyon, ön tanımı

void oyuncuBilgisiKopyala(oyuncu*, oyuncu); // Oyuncu değişken bilgilerini kopyalamak için fonksiyon, ön tanımı

int oyunBittiMi(int ,char**); // Oyun tahtasında yapılacak hamle kalıp kalmadığını kontrol eden fonksiyon, ön tanımı

int hamleGecerliMi(int, char**, int, int, int, int); // Kullanıcının girmiş olduğu hamlenin geçerli olup olmadığını kontrol eden fonksiyon, ön tanımı

int hamleSayisi(int, char**, int, int, int, int); // Verilen koordinatlarda kaç adet hamle yapıldığını sayan fonksiyon, ön tanımı

int tasHamleSayisi(int, char**, int, int, int, int, char); // İstenilen taşın olduğu en fazla hamleyi bulma fonksiyonu, ön tanımı

char ** hamleYapma(int, char**, int, int, int, int, oyuncu*); // Kullanıcının hamle yapması sonucu puan ve taş bilgilerini güncelleyen ve oyun tahtasının son hâlini oluşturan fonksiyon, ön tanımı

void oyuncuVsOyuncu(int, char*, char*); // Oyuncuya karşı oyuncu modu için fonksiyon, ön tanımı

void oyuncuVsOyuncuDevam(); // Kaydedilmiş oyuncuVsOyuncu moduna devam için fonksiyon, ön tanımı

void oyuncuVsComputer(int, char*); // Bilgisayara karşı oynama modu için fonksiyon, ön tanımı

void oyuncuVsComputerDevam(); // Kaydedilmiş oyuncuVsComputer moduna devam için fonksiyon, ön tanımı

void bilgisayarMod(int, char**, oyuncu*, oyuncu); // Agresif modda PC'nin yapacağı hamle fonksiyonu, ön tanımı

void anaMenu(); // main fonksiyonu içindeki menü için fonksiyon, ön tanımı

int main()
{
    anaMenu();
    return 0;
}

char ** oyunTahtasiOlustur(int boyut) // Oyun tahtası oluşturmak için kullanılacak fonksiyon
{
    srand(time(0)); // Rastgele sayı oluşturmak için başlangıç tanımlaması
    int eksikTas; // Oyun tahtasının boyutu nedeniyle tüm taşların eşit sayıda olmaması söz konusudur. Bu nedenle fazladan gereken taş sayısı için bir değişken oluşturuldu.
    int i, j; // for döngülerinde kullanmak için tanımlanmış değişken(ler)
    int hangiTas; // Rastgele oluşturulan sayılarla oluşturulan matris üzerine taşlar rastgele dağıtılacak.
    int flag = 0; // While döngüsünden çıkış yapıp yapmayacağımızın kontrolü için flag değişkeni
    char ** oyunTahtasi; // Oluşturulacak oyun tahtası matrisi için tanımlama
    tas tasA, tasB, tasC, tasD, tasE; // Oyun tahtasındaki taş bilgilerini tanımlama
    tasA.tasRengi = 'A';
    tasB.tasRengi = 'B';
    tasC.tasRengi = 'C';
    tasD.tasRengi = 'D';
    tasE.tasRengi = 'E';
    while ((boyut<6) || (boyut>20)) // Kullanıcının girdiği değerin oyun tahtası oluşturmaya uygun olup olmadığının kontrolü
    {
        printf("\nLütfen geçerli bir tahta boyutu değeri giriniz:\n"); // Geçersiz değer girildiyse kullanıcıdan tekrar değer alma
        scanf("%d", &boyut);
    }
    tasA.tasSayisi = (boyut*boyut)/5; // Alandaki tüm taşların 5'te 1'i kadar o renkte taş vardır.
    tasB.tasSayisi = (boyut*boyut)/5;
    tasC.tasSayisi = (boyut*boyut)/5;
    tasD.tasSayisi = (boyut*boyut)/5;
    tasE.tasSayisi = (boyut*boyut)/5;
    eksikTas = (boyut*boyut)%5; // Oyun tahtasındaki tüm taş sayının 5'e tam bölünmemesi durumunda eksik taş oluşur.
    if (eksikTas != 0) // Eksik taş sayısı 0 ise tam bölünmüştür, ek işleme gerek yoktur.
    {
        if (eksikTas == 4) // Eksik taş sayısı 0'dan farklı ise A'dan başlayıp E'ye kadar birer taş arttırırız.
        {
            tasA.tasSayisi += 1;
            tasB.tasSayisi += 1;
            tasC.tasSayisi += 1;
            tasD.tasSayisi += 1;
        }
        else if (eksikTas == 3)
        {
            tasA.tasSayisi += 1;
            tasB.tasSayisi += 1;
            tasC.tasSayisi += 1;
        }
        else if (eksikTas == 2)
        {
            tasA.tasSayisi += 1;
            tasB.tasSayisi += 1;
        }
        else if (eksikTas == 1)
        {
            tasA.tasSayisi += 1;
        }
    }
    boyut += 4; // Oluşturulacak oyun tahtası üzerinde yapılacak işlemlerde oyun tahtasının dışına taşma gibi durumların önüne geçmek için boyutu ikişer arttırıp oyun tahtasının dışını 'X' ile doldururuz.
    oyunTahtasi = (char**)calloc(boyut, sizeof(char*)); // Oyun tahtasının (Matrisin) satırlarını tanımlama
    for (i = 0; i < boyut; i++) // for döngüsü yardımıyla oyun tahtasının (Matrisin) sütunlarını tanımlama
    {
        oyunTahtasi[i] = (char*)calloc(boyut, sizeof(char));
    }
    for (i = 0; i < boyut; i++) // Oyun tahtasına 'X' leri ve taşları yerleştirme
    {
        if ((i == 0) || (i == 1) || (i == (boyut-1)) || (i == (boyut-2))) // Oyun tahtasının üst ve alt dışındaysak tüm satır 'X' olur.
        {
            for (j = 0; j < boyut; j++)
            {
                oyunTahtasi[i][j] = 'X';
            }
            
        }
        else // Oyun tahtasının orta kısımlarında sadece ilk ve son sütun 'X' olur, geri kalanlar rastgele taş olur.
        {
            for (j = 0; j < boyut; j++)
            {
                flag = 0; // Her j döngüsü başında flag = 0 ile while döngüsünün bozulması engellenir.
                if ((j == 0)||(j == 1) || (j == (boyut-1)) || (j == (boyut-2))) // İlk veya son sütun mu diye bakıyoruz.
                {
                    oyunTahtasi[i][j] = 'X';
                }
                else
                {
                    while (flag == 0)
                    {
                        hangiTas = rand() % 100; // 0 ile 99 arasında değerler üretip bu değerlere göre oyun tahtasına taşlar rastgele yerleşir. Taşların daha dağınık dağılması için 100'e kadar değer alıp 5'e bölümünden kalana bakarız.
                        if (((hangiTas%5) == 0) && (tasA.tasSayisi != 0)) // A taşlarını yerleştirme
                        {
                            oyunTahtasi[i][j] = tasA.tasRengi;
                            tasA.tasSayisi -= 1;
                            flag = 1;
                        }
                        else if (((hangiTas%5) == 1) && (tasB.tasSayisi != 0)) // B taşlarını yerleştirme
                        {
                            oyunTahtasi[i][j] = tasB.tasRengi;
                            tasB.tasSayisi -= 1;
                            flag = 1;
                        }
                        else if (((hangiTas%5) == 2) && (tasC.tasSayisi != 0)) // C taşlarını yerleştirme
                        {
                            oyunTahtasi[i][j] = tasC.tasRengi;
                            tasC.tasSayisi -= 1;
                            flag = 1;
                        }
                        else if (((hangiTas%5) == 3) && (tasD.tasSayisi != 0)) // D taşlarını yerleştirme
                        {
                            oyunTahtasi[i][j] = tasD.tasRengi;
                            tasD.tasSayisi -= 1;
                            flag = 1;
                        }
                        else if (((hangiTas%5) == 4) && (tasE.tasSayisi != 0)) // E taşlarını yerleştirme
                        {
                            oyunTahtasi[i][j] = tasE.tasRengi;
                            tasE.tasSayisi -= 1;
                            flag = 1;
                        }
                    }
                }
            }
        }
    }
    oyunTahtasi[(boyut-2)/2][(boyut-2)/2] = '_'; // Oyun tahtasının tam ortasındaki 4 taşı kaldırma 
    oyunTahtasi[(boyut-2)/2][((boyut-2)/2)+1] = '_';
    oyunTahtasi[((boyut-2)/2)+1][(boyut-2)/2] = '_';
    oyunTahtasi[((boyut-2)/2)+1][((boyut-2)/2)+1] = '_';
    return oyunTahtasi; // Oyun tahtasını bir değişkene atama gibi işlemler için fonksiyonun sonunda fonksiyon değeri olarak döndürürüz.
}

void oyunTahtasiYazdir(int boyut, char **oyunTahtasi, oyuncu Oyuncu1, oyuncu Oyuncu2) // Oyun tahtasını ekrana yazdırmak için fonksiyon
{
    int i,j; // for döngüsü için tanımlanan değişkenler
    printf("\n%s\t\tPuan:%d\tFazla Taş:%d\tA:%d B:%d C:%d D:%d E:%d\n\n", Oyuncu1.isim, Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi); // İlk oyuncunun bilgilerini ekrana yazdırma
    for (i = 1; i < (boyut+2); i++) // Oyun tahtasını ekrana yazdırma, i = 1 olma nedeni tahta dışındaki 'X'leri ekrana yazdırmamak
    {
        for (j = 1; j < (boyut+2); j++)
        {
            if (i == 1) // i = 1 demek tahtanın dışındaki ilk üst satır demek, oradaki 'X'leri yazdırmak yerine sütun bilgilerini yazdırırız.
            {
                printf(BLACK "|%d|" RESET, (j-1));
                if (j == 1)
                {
                    printf("\t");
                }
            }
            else if (j == 1) // j = 1 demek tahtanın dışındaki ilk sol sütun demektir, oradaki 'X'leri yazdırmak yerine satır bilgilerini yazdırırız.
            {
                printf(BLACK "|%d|\t" RESET, (i-1));
            }
            else if (oyunTahtasi[i][j] == 'A') // A harfini yazarken kırmızı yazmak için kontrol
            {
                if (j<11)
                {
                    printf(RED "|%c|" RESET, oyunTahtasi[i][j]); 
                }
                else // İki basamaklı sayılarda harflerin tek karakter kaplaması nedeniyle oluşacak şekil bozukluğunu önlemek için bir karakter boşluk bırakılır 10. sütundan itibaren
                {
                    printf(RED "|%c%c|" RESET, oyunTahtasi[i][j], oyunTahtasi[i][j]); 
                }
            }
            else if (oyunTahtasi[i][j] == 'B') // B harfini yazarken yeşil yazmak için kontrol
            {
                if (j<11)
                {
                    printf(GREEN "|%c|" RESET, oyunTahtasi[i][j]); 
                }
                else // İki basamaklı sayılarda harflerin tek karakter kaplaması nedeniyle oluşacak şekil bozukluğunu önlemek için bir karakter boşluk bırakılır 10. sütundan itibaren
                {
                    printf(GREEN "|%c%c|" RESET, oyunTahtasi[i][j], oyunTahtasi[i][j]); 
                }
            }
            else if (oyunTahtasi[i][j] == 'C') // C harfini yazarken sarı yazmak için kontrol
            {
                if (j<11)
                {
                    printf(YELLOW "|%c|" RESET, oyunTahtasi[i][j]); 
                }
                else // İki basamaklı sayılarda harflerin tek karakter kaplaması nedeniyle oluşacak şekil bozukluğunu önlemek için bir karakter boşluk bırakılır 10. sütundan itibaren
                {
                    printf(YELLOW "|%c%c|" RESET, oyunTahtasi[i][j], oyunTahtasi[i][j]); 
                }
            }
            else if (oyunTahtasi[i][j] == 'D') // D harfini yazarken mavi yazmak için kontrol
            {
                if (j<11)
                {
                    printf(BLUE "|%c|" RESET, oyunTahtasi[i][j]); 
                }
                else // İki basamaklı sayılarda harflerin tek karakter kaplaması nedeniyle oluşacak şekil bozukluğunu önlemek için bir karakter boşluk bırakılır 10. sütundan itibaren
                {
                    printf(BLUE "|%c%c|" RESET, oyunTahtasi[i][j], oyunTahtasi[i][j]); 
                }
            }
            else if (oyunTahtasi[i][j] == 'E') // E harfini yazarken mor yazmak için kontrol
            {
                if (j<11)
                {
                    printf(PURPLE "|%c|" RESET, oyunTahtasi[i][j]); 
                }
                else // İki basamaklı sayılarda harflerin tek karakter kaplaması nedeniyle oluşacak şekil bozukluğunu önlemek için bir karakter boşluk bırakılır 10. sütundan itibaren
                {
                    printf(PURPLE "|%c%c|" RESET, oyunTahtasi[i][j], oyunTahtasi[i][j]); 
                }
            }
            else // Yukarıdakilerin hiçbiri değilse demek ki boş yerdir, normal beyaz renkle yazılır. (Yukarıda renkli yazmalardan sonra reset ile renk sıfırlaması yapılmaktadır.)
            {
                if (j<11)
                {
                    printf("|%c|", oyunTahtasi[i][j]); 
                }
                else // İki basamaklı sayılarda harflerin tek karakter kaplaması nedeniyle oluşacak şekil bozukluğunu önlemek için bir karakter boşluk bırakılır 10. sütundan itibaren
                {
                    printf("|%c%c|", oyunTahtasi[i][j], oyunTahtasi[i][j]); 
                }
            }
        }
        printf("\n");
    }
    printf("\n%s\t\tPuan:%d\tFazla Taş:%d\tA:%d B:%d C:%d D:%d E:%d\n\n", Oyuncu2.isim, Oyuncu2.puan, Oyuncu2.fazlaTas, Oyuncu2.tasA.tasSayisi, Oyuncu2.tasB.tasSayisi, Oyuncu2.tasC.tasSayisi, Oyuncu2.tasD.tasSayisi, Oyuncu2.tasE.tasSayisi); // İkinci oyuncunun bilgilerini ekrana yazdırma
}

void skorTablosuYazdir(oyuncu Oyuncu1, oyuncu Oyuncu2) // Skor tablosunu ekrana yazdırmak için fonksiyon
{
    printf("\n\t"YELLOW"%s\t%s\n" RESET, Oyuncu1.isim, Oyuncu2.isim); // Oyuncu isimlerini yazdırma
    printf(PURPLE "\nPuan:" RESET "\t%d\t%d\n", Oyuncu1.puan, Oyuncu2.puan); // Oyuncu puanlarını yazdırma
    printf(PURPLE "\nF.Taş:" RESET "\t%d\t%d\n", Oyuncu1.fazlaTas, Oyuncu2.fazlaTas); // Oyuncu fazla taşları yazdırma
    printf(PURPLE "\nA:" RESET "\t%d\t%d\t\n", Oyuncu1.tasA.tasSayisi, Oyuncu2.tasA.tasSayisi); // Oyuncu A taş sayısı yazdırma
    printf(PURPLE "\nB:" RESET "\t%d\t%d\t\n", Oyuncu1.tasB.tasSayisi, Oyuncu2.tasB.tasSayisi); // Oyuncu B taş sayısı yazdırma
    printf(PURPLE "\nC:" RESET "\t%d\t%d\t\n", Oyuncu1.tasC.tasSayisi, Oyuncu2.tasC.tasSayisi); // Oyuncu C taş sayısı yazdırma
    printf(PURPLE "\nD:" RESET "\t%d\t%d\t\n", Oyuncu1.tasD.tasSayisi, Oyuncu2.tasD.tasSayisi); // Oyuncu D taş sayısı yazdırma
    printf(PURPLE "\nE:" RESET "\t%d\t%d\t\n", Oyuncu1.tasE.tasSayisi, Oyuncu2.tasE.tasSayisi); // Oyuncu E taş sayııs yazdırma
    if (Oyuncu1.puan > Oyuncu2.puan) // Oyuncu1 puanı yüksekse kazanan odur.
    {
        printf(RED "\nKAZANAN:\t" RESET "%s\n", Oyuncu1.isim); // Ekrana Oyuncu1'in kazandığını yazma
    }
    else if (Oyuncu1.puan < Oyuncu2.puan) // Oyuncu2 puanı yüksekse kazanan odur.
    {
        printf(RED "\nKAZANAN:\t" RESET "%s\n", Oyuncu2.isim); // Ekrana Oyuncu2'nin kazandığını yazma
    }
    else // Puanlar eşitse fazla taş sayısa fazla olan kazanır.
    {
        if (Oyuncu1.fazlaTas > Oyuncu2.fazlaTas) // Oyuncu1 fazla taşı yüksekse kazanan odur.
        {
            printf(RED "\nKAZANAN:\t" RESET "%s\n", Oyuncu1.isim); // Ekrana Oyuncu1'in kazandığını yazma
        }
        else if (Oyuncu1.fazlaTas < Oyuncu2.fazlaTas) // Oyuncu2 fazla taşı yüksekse kazanan odur.
        {
            printf(RED "\nKAZANAN:\t" RESET "%s\n", Oyuncu2.isim); // Ekrana Oyuncu2'nin kazandığını yazma
        }
        else // Eşitse beraber bitmiştir.
        {
            printf(BLUE "\nBERABERE\n" RESET); // Berabere yazdırma
        }
    }
}

void oyunTahtasiKopyala(int boyut, char** ilkTahta, char** sonTahta) // Oyun tahtasının ilk ve son hâlini kopyalamak için fonksiyon
{
    int i, j; // for döngüleri için tanımlanmış değişkenler
    for (i = 0; i < (boyut+4); i++)
    {
        for (j = 0; j < (boyut+4); j++)
        {
            ilkTahta[i][j] = sonTahta[i][j];
        }
    }
}

void oyuncuBilgisiKopyala(oyuncu* bilgiAlacak, oyuncu bilgiVerecek) //Oyuncu değişken bilgilerini kopyalamak için fonksiyon
{
    bilgiAlacak->fazlaTas = bilgiVerecek.fazlaTas;
    bilgiAlacak->puan = bilgiVerecek.puan;
    bilgiAlacak->tasA.tasSayisi = bilgiVerecek.tasA.tasSayisi;
    bilgiAlacak->tasB.tasSayisi = bilgiVerecek.tasB.tasSayisi;
    bilgiAlacak->tasC.tasSayisi = bilgiVerecek.tasC.tasSayisi;
    bilgiAlacak->tasD.tasSayisi = bilgiVerecek.tasD.tasSayisi;
    bilgiAlacak->tasE.tasSayisi = bilgiVerecek.tasE.tasSayisi;
}

int oyunBittiMi(int boyut, char **oyunTahtasi) // Oyun tahtasında yapılacak hamle kalıp kalmadığını kontrol eden fonksiyon
{
    int i, j; // while döngülerinde kullanılacak değişken(ler)
    int hamle = 0; // Oyunda yapılacak hamle sayısını tutan değişken
    for (i = 2; i < (boyut+2); i++) // Aşağı yönde yapılacak hamle var mı diye kontrol yapma
    {
        for (j = 2; j < (boyut+2); j++)
        {
            if ((oyunTahtasi[i][j] != '_') && (oyunTahtasi[i+1][j] != '_') && (oyunTahtasi[i+2][j] == '_'))  // İlk 2 satır boş değil ve son satır boş ise aşağı hamle yapılabilir demektir.
            {
                hamle += 1;
            }
        }
    }
    for (i = 2; i < (boyut+2); i++) // Yukarı yönde yapılacak hamle var mı diye kontrol yapma
    {
        for (j = 2; j < (boyut+2); j++)
        {
            if ((oyunTahtasi[i][j] != '_') && (oyunTahtasi[i-1][j] != '_') && (oyunTahtasi[i-2][j] == '_'))  // Son 2 satır boş değil ve ilk satır boş ise yukarı hamle yapılabilir demektir.
            {
                hamle += 1;
            }
        }
    }
    for (i = 2; i < (boyut+2); i++) // Sağ yönde yapılacak hamle var mı diye kontrol yapma
    {
        for (j = 2; j < (boyut+2); j++)
        {
            if ((oyunTahtasi[j][i] != '_') && (oyunTahtasi[j][i+1] != '_') && (oyunTahtasi[j][i+2] == '_'))  // İlk 2 sütun boş değil ve son sütun boş ise sağ hamle yapılabilir demektir.
            {
                hamle += 1;
            }
        }
    }
    for (i = 2; i < (boyut+2); i++) // Sol yönde yapılacak hamle var mı diye kontrol yapma
    {
        for (j = 2; j < (boyut+2); j++)
        {
            if ((oyunTahtasi[j][i] != '_') && (oyunTahtasi[j][i-1] != '_') && (oyunTahtasi[j][i-2] == '_'))  // Son 2 sütun boş değil ve ilk sütun boş ise sağ hamle yapılabilir demektir.
            {
                hamle += 1;
            }
        }
    }
    if (hamle == 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int hamleGecerliMi(int boyut, char **oyunTahtasi, int tasSatir, int tasSutun, int hamleSatir, int hamleSutun) //Kullanıcının girmiş olduğu hamlenin geçerli olup olmadığını kontrol eden fonksiyon
{
    int yolSatir, yolSutun; // Yolları kontrol ederken satır ve sütun değişikliklerinde kullanılacak değişkenlerin tanımı
    int i, j; // for döngüsünde kullanmak için tanımlanan değişkenler
    char oncekiHamle; // Daha önce geçtiğimiz yola geri dönmemek için kullanılacak değişken, D = Aşağı, U = Yukarı, R = Sağ, L = Sol
    char oynananTas; // Oynanacak taşın rengini (harfini) tutacak değişken
    if ((tasSatir == hamleSatir) && (tasSutun == hamleSutun)) // Oyuncu taşın hareket ettirileceği yer olarak taşın konumunu mu girdi diye kontrol ediyoruz. Taş ve hamle konumu aynıysa 0 döndürürüz.
    {
        return 0;
    }
    if (oyunTahtasi[hamleSatir][hamleSutun] != '_') // Hamle yapılacak noktada taş varsa veya tahtanın dışıysa hamle geçersizdir ve 0 değerini döndürürüz.
    {
        return 0;
    }
    if ((tasSatir > boyut) && (tasSutun > boyut) && (hamleSatir > boyut) && (hamleSutun > boyut) && (tasSatir < 1) && (tasSutun < 1) && (hamleSatir < 1) && (hamleSutun < 1)) // Tahtanın dışında olan bir değer girilip girilmediğinin kontrolü, tahta dışı ise 0 döndürür.
    {
        return 0;
    }
    if ((oyunTahtasi[tasSatir][tasSutun] == '_') && (oyunTahtasi[tasSatir][tasSutun] == 'X')) // Seçilen taş koordinatında taş olup olmadığının kontrolü, taş yoksa 0 değerini döndürürüz.
    {
        return 0;
    }
    oynananTas = oyunTahtasi[tasSatir][tasSutun]; // Fonksiyon sonunda taşı eski yerine koymak için oynananTas isimli değişkenle eski taşın renk (harf) bilgisini tutuyoruz.
    oyunTahtasi[tasSatir][tasSutun] = '_'; // Taşın bulunduğu koordinat '_' karakteri ile güncellenir. Bu sayede taşın oynanacağı noktadan taşın ilk konumuna kadar bir yol var mı diye kontrol yaparız.
    yolSatir = hamleSatir; // yol değişkenlerine hamle değişkenlerinin değerini atıyoruz.
    yolSutun = hamleSutun;
    oncekiHamle = 'x'; // Tanımsız olmaması için rastgele bir değer atıyoruz.
    while ((oyunTahtasi[hamleSatir][hamleSutun] != 'S') && (oyunTahtasi[tasSatir][tasSutun] != 'S')) // 'S' char'ının olduğu noktalar oynanabilecek hamleleri belirtmek için kullanılacak.
    {
        if ((oyunTahtasi[yolSatir-1][yolSutun] != '_') && (oyunTahtasi[yolSatir-2][yolSutun] == '_') && (oncekiHamle != 'D')) // Yukarı yönde hamle var mı diye kontrol yapıyoruz.
        {
            yolSatir -= 2; // Yukarı yönde hamle varsa oradaki boşluk yeni yol koordinatımız olur.
            oncekiHamle = 'U'; // Sonraki hamlede aşağı hamlesi yapmamak için oncekiHamle'yi U yaparız.
        }
        else if ((oyunTahtasi[yolSatir][yolSutun+1] != '_') && (oyunTahtasi[yolSatir][yolSutun+2] == '_') && (oncekiHamle != 'L')) // Sağ yönde hamle var mı diye kontrol yapıyoruz.
        {
            yolSutun += 2; // Sağ yönde hamle varsa oradaki boşluk yeni yol koordinatımız olur.
            oncekiHamle = 'R'; // Sonraki hamlede sol hamlesi yapmamak için oncekiHamle'yi R yaparız.

        }
        else if ((oyunTahtasi[yolSatir+1][yolSutun] != '_') && (oyunTahtasi[yolSatir+2][yolSutun] == '_') && (oncekiHamle != 'U')) // Aşağı yönde hamle var mı diye kontrol yapıyoruz.
        {
            yolSatir += 2; // Aşağı yönde hamle varsa oradaki boşluk yeni yol koordinatımız olur.
            oncekiHamle = 'D'; // Sonraki hamlede yukarı hamlesi yapmamak için oncekiHamle'yi D yaparız.
        }
        else if ((oyunTahtasi[yolSatir][yolSutun-1] != '_') && (oyunTahtasi[yolSatir][yolSutun-2] == '_') && (oncekiHamle != 'R')) // Sol yönde hamle var mı diye kontrol yapıyoruz.
        {
            yolSutun -= 2;
            oncekiHamle = 'L'; // Sonraki hamlede sağ hamlesi yapmamak için oncekiHamle'yi L yaparız.
        }
        else // Bulunduğumuz nokta yapacak hiçbir hamle kalmadıysa bulunduğumuz noktaya 'S' karakterini koyup tekrar başa dönüp diğer yolları deniyoruz.
        {
            oyunTahtasi[yolSatir][yolSutun] = 'S';
            yolSatir = hamleSatir;
            yolSutun = hamleSutun;
            oncekiHamle = 'x'; // Sonraki kontrollerde çakışma olmaması için oncekiHamle değişkenini sıfırlarız (Kontrolde olmayan bir değer veririz.).
        }
    }
    if (oyunTahtasi[tasSatir][tasSutun] == 'S') // Taşın bulunduğu nokta S ise hamlemiz geçerlidir.
    {
        oyunTahtasi[tasSatir][tasSutun] = oynananTas; // Taşı eski yerine koyuyoruz.
        for (i = 1; i < (boyut+1); i++) // Oyun tahtasına yerleştirdiğimiz 'S' karakterlerini boşluk karakterleri ile güncelleme
        {
            for (j = 1; j < (boyut+1); j++)
            {
                if (oyunTahtasi[i][j] == 'S')
                {
                    oyunTahtasi[i][j] = '_';
                }
            }
        }
        return 1;
    }
    else // Taşın bulunduğu nokta S değil ise hamle geçersizdir.
    {
        oyunTahtasi[tasSatir][tasSutun] = oynananTas; // Taşı eski yerine koyuyoruz.
        for (i = 1; i < (boyut+1); i++) // Oyun tahtasına yerleştirdiğimiz 'S' karakterlerini boşluk karakterleri ile güncelleme
        {
            for (j = 1; j < (boyut+1); j++)
            {
                if (oyunTahtasi[i][j] == 'S')
                {
                    oyunTahtasi[i][j] = '_';
                }
            }
        }
        return 0;
    }
}

int hamleSayisi(int boyut, char** oyunTahtasi, int tasSatir, int tasSutun, int hamleSatir, int hamleSutun) // Verilen koordinatlarda kaç adet hamle yapıldığını sayan fonksiyon
{
    int hamle = 0; // Hamle sayısını toplamada kullanılacak değişken
    int kontrolHamle = 0; // S noktasına gelindiğinde hamle'yi sıfırlayıp kontrolHamle değişkenine atarız.
    int yolSatir, yolSutun; // Yolları kontrol ederken satır ve sütun değişikliklerinde kullanılacak değişkenlerin tanımı
    int i, j; // for döngüsünde kullanmak için tanımlanan değişkenler
    char oncekiHamle; // Daha önce geçtiğimiz yola geri dönmemek için kullanılacak değişken, D = Aşağı, U = Yukarı, R = Sağ, L = Sol
    char oynananTas; // Oynanacak taşın rengini (harfini) tutacak değişken
    oynananTas = oyunTahtasi[tasSatir][tasSutun]; // Fonksiyon sonunda taşı eski yerine koymak için oynananTas isimli değişkenle eski taşın renk (harf) bilgisini tutuyoruz.
    oyunTahtasi[tasSatir][tasSutun] = '_'; // Taşın bulunduğu koordinat '_' karakteri ile güncellenir. Bu sayede taşın oynanacağı noktadan taşın ilk konumuna kadar bir yol var mı diye kontrol yaparız.
    yolSatir = hamleSatir; // yol değişkenlerine hamle değişkenlerinin değerini atıyoruz.
    yolSutun = hamleSutun;
    oncekiHamle = 'x'; // Tanımsız olmaması için rastgele bir değer atıyoruz.
    while ((oyunTahtasi[hamleSatir][hamleSutun] != 'S') && (oyunTahtasi[tasSatir][tasSutun] != 'S')) // 'S' char'ının olduğu noktalar oynanabilecek hamleleri belirtmek için kullanılacak.
    {
        if ((oyunTahtasi[yolSatir-1][yolSutun] != '_') && (oyunTahtasi[yolSatir-2][yolSutun] == '_') && (oncekiHamle != 'D')) // Yukarı yönde hamle var mı diye kontrol yapıyoruz.
        {
            yolSatir -= 2; // Yukarı yönde hamle varsa oradaki boşluk yeni yol koordinatımız olur.
            oncekiHamle = 'U'; // Sonraki hamlede aşağı hamlesi yapmamak için oncekiHamle'yi U yaparız.
            hamle += 1;
        }
        else if ((oyunTahtasi[yolSatir][yolSutun+1] != '_') && (oyunTahtasi[yolSatir][yolSutun+2] == '_') && (oncekiHamle != 'L')) // Sağ yönde hamle var mı diye kontrol yapıyoruz.
        {
            yolSutun += 2; // Sağ yönde hamle varsa oradaki boşluk yeni yol koordinatımız olur.
            oncekiHamle = 'R'; // Sonraki hamlede sol hamlesi yapmamak için oncekiHamle'yi R yaparız.
            hamle += 1;
        }
        else if ((oyunTahtasi[yolSatir+1][yolSutun] != '_') && (oyunTahtasi[yolSatir+2][yolSutun] == '_') && (oncekiHamle != 'U')) // Aşağı yönde hamle var mı diye kontrol yapıyoruz.
        {
            yolSatir += 2; // Aşağı yönde hamle varsa oradaki boşluk yeni yol koordinatımız olur.
            oncekiHamle = 'D'; // Sonraki hamlede yukarı hamlesi yapmamak için oncekiHamle'yi D yaparız.
            hamle += 1;
        }
        else if ((oyunTahtasi[yolSatir][yolSutun-1] != '_') && (oyunTahtasi[yolSatir][yolSutun-2] == '_') && (oncekiHamle != 'R')) // Sol yönde hamle var mı diye kontrol yapıyoruz.
        {
            yolSutun -= 2;
            oncekiHamle = 'L'; // Sonraki hamlede sağ hamlesi yapmamak için oncekiHamle'yi L yaparız.
            hamle += 1;
        }
        else // Bulunduğumuz nokta yapacak hiçbir hamle kalmadıysa bulunduğumuz noktaya 'S' karakterini koyup tekrar başa dönüp diğer yolları deniyoruz.
        {
            oyunTahtasi[yolSatir][yolSutun] = 'S';
            yolSatir = hamleSatir;
            yolSutun = hamleSutun;
            kontrolHamle = hamle; // kontrolHamle değişkenine toplam hamle sayısını atama
            hamle = 0; // Yeni yol kontrolünde hamle sayısını sıfırlama
            oncekiHamle = 'x'; // Sonraki kontrolde sorun olmaması için tekrardan 'x' değeri veririz.
        }
    }
    if (oyunTahtasi[tasSatir][tasSutun] == 'S') // Taşın bulunduğu nokta S ise hamlemiz geçerlidir.
    {
        oyunTahtasi[tasSatir][tasSutun] = oynananTas; // Taşı eski yerine koyuyoruz.
        for (i = 1; i < (boyut+1); i++) // Oyun tahtasına yerleştirdiğimiz 'S' karakterlerini boşluk karakterleri ile güncelleme
        {
            for (j = 1; j < (boyut+1); j++)
            {
                if (oyunTahtasi[i][j] == 'S')
                {
                    oyunTahtasi[i][j] = '_';
                }
            }
        }
        return kontrolHamle; // Elimizdeki hamle sayısını döndürürüz.
    }
    else // Yol bulunamaz veya fonksiyonda sıkıntı çıkarsa fonksiyon 0 değeri döndürür.
    {
        return 0;
    }
}

int tasHamleSayisi(int boyut, char** oyunTahtasi, int tasSatir, int tasSutun, int hamleSatir, int hamleSutun, char tas) // İstenilen taşın olduğu en fazla hamleyi bulma fonksiyonu
{
    int yolSatir, yolSutun; // Yolları kontrol ederken satır ve sütun değişikliklerinde kullanılacak değişkenlerin tanımı
    int i, j; // for döngüsünde kullanmak için tanımlanan değişkenler
    int tasVarMi = 0; // İstenilen taşın olup olmadığı bilgisini tutan değişken
    int kontrolTasVarMi; // Önceki kontroldeki taş sayısını tutmak için değişken 
    int tasVarMiMax = 0; // İstenilen taştan en fazla alan yolu bulmak için kontrol amaçlı kullanılacak değişken
    char oncekiHamle; // Daha önce geçtiğimiz yola geri dönmemek için kullanılacak değişken, D = Aşağı, U = Yukarı, R = Sağ, L = Sol
    char oynananTas; // Oynanacak taşın rengini (harfini) tutacak değişken
    oynananTas = oyunTahtasi[tasSatir][tasSutun]; // Fonksiyon sonunda taşı eski yerine koymak için oynananTas isimli değişkenle eski taşın renk (harf) bilgisini tutuyoruz.
    oyunTahtasi[tasSatir][tasSutun] = '_'; // Taşın bulunduğu koordinat '_' karakteri ile güncellenir. Bu sayede taşın oynanacağı noktadan taşın ilk konumuna kadar bir yol var mı diye kontrol yaparız.
    yolSatir = hamleSatir; // yol değişkenlerine hamle değişkenlerinin değerini atıyoruz.
    yolSutun = hamleSutun;
    oncekiHamle = 'x'; // Tanımsız olmaması için rastgele bir değer atıyoruz.
    while ((oyunTahtasi[hamleSatir][hamleSutun] != 'S') && (oyunTahtasi[tasSatir][tasSutun] != 'S')) // 'S' char'ının olduğu noktalar oynanabilecek hamleleri belirtmek için kullanılacak.
    {
        if ((oyunTahtasi[yolSatir-1][yolSutun] != '_') && (oyunTahtasi[yolSatir-2][yolSutun] == '_') && (oncekiHamle != 'D')) // Yukarı yönde hamle var mı diye kontrol yapıyoruz.
        {
            if (oyunTahtasi[yolSatir-1][yolSutun] == tas) // İstenilen taş var mı diye kontrol yapıyoruz
            {
                tasVarMi += 1;
            }
            yolSatir -= 2; // Yukarı yönde hamle varsa oradaki boşluk yeni yol koordinatımız olur.
            oncekiHamle = 'U'; // Sonraki hamlede aşağı hamlesi yapmamak için oncekiHamle'yi U yaparız.
        }
        else if ((oyunTahtasi[yolSatir][yolSutun+1] != '_') && (oyunTahtasi[yolSatir][yolSutun+2] == '_') && (oncekiHamle != 'L')) // Sağ yönde hamle var mı diye kontrol yapıyoruz.
        {
            if (oyunTahtasi[yolSatir][yolSutun+1] == tas) // İstenilen taş var mı diye kontrol yapıyoruz
            {
                tasVarMi += 1;
            }
            yolSutun += 2; // Sağ yönde hamle varsa oradaki boşluk yeni yol koordinatımız olur.
            oncekiHamle = 'R'; // Sonraki hamlede sol hamlesi yapmamak için oncekiHamle'yi R yaparız.
        }
        else if ((oyunTahtasi[yolSatir+1][yolSutun] != '_') && (oyunTahtasi[yolSatir+2][yolSutun] == '_') && (oncekiHamle != 'U')) // Aşağı yönde hamle var mı diye kontrol yapıyoruz.
        {
            if (oyunTahtasi[yolSatir+1][yolSutun] == tas) // İstenilen taş var mı diye kontrol yapıyoruz
            {
                tasVarMi += 1;
            }
            yolSatir += 2; // Aşağı yönde hamle varsa oradaki boşluk yeni yol koordinatımız olur.
            oncekiHamle = 'D'; // Sonraki hamlede yukarı hamlesi yapmamak için oncekiHamle'yi D yaparız.
        }
        else if ((oyunTahtasi[yolSatir][yolSutun-1] != '_') && (oyunTahtasi[yolSatir][yolSutun-2] == '_') && (oncekiHamle != 'R')) // Sol yönde hamle var mı diye kontrol yapıyoruz.
        {
            if (oyunTahtasi[yolSatir][yolSutun-1] == tas) // İstenilen taş var mı diye kontrol yapıyoruz
            {
                tasVarMi += 1;
            }
            yolSutun -= 2;
            oncekiHamle = 'L'; // Sonraki hamlede sağ hamlesi yapmamak için oncekiHamle'yi L yaparız.
        }
        else // Bulunduğumuz nokta yapacak hiçbir hamle kalmadıysa bulunduğumuz noktaya 'S' karakterini koyup tekrar başa dönüp diğer yolları deniyoruz.
        {
            oyunTahtasi[yolSatir][yolSutun] = 'S';
            yolSatir = hamleSatir;
            yolSutun = hamleSutun;
            kontrolTasVarMi = tasVarMi; // Taş sayı bilgisini aktarma;
            tasVarMi = 0; // Yeni yol kontrolünde hamle sayısını sıfırlama
            oncekiHamle = 'x'; // Sonraki kontrolde sorun olmaması için tekrardan 'x' karakteri verilir.
        }
    }
    if (oyunTahtasi[tasSatir][tasSutun] == 'S') // Taşın bulunduğu nokta S ise hamlemiz geçerlidir.
    {
        oyunTahtasi[tasSatir][tasSutun] = oynananTas; // Taşı eski yerine koyuyoruz.
        for (i = 1; i < (boyut+1); i++) // Oyun tahtasına yerleştirdiğimiz 'S' karakterlerini boşluk karakterleri ile güncelleme
        {
            for (j = 1; j < (boyut+1); j++)
            {
                if (oyunTahtasi[i][j] == 'S')
                {
                    oyunTahtasi[i][j] = '_';
                }
            }
        }
        return kontrolTasVarMi; // Elimizdeki hamle sayısını döndürürüz.
    }
    else // Yol bulunamaz veya fonksiyonda sıkıntı çıkarsa fonksiyon 0 değeri döndürür.
    {
        return 0;
    }
}

char ** hamleYapma(int boyut, char **oyunTahtasi, int tasSatir, int tasSutun, int hamleSatir, int hamleSutun, oyuncu *anaoyuncu) // Kullanıcının hamle yapması sonucu puan ve taş bilgilerini güncelleyen ve oyun tahtasının son hâlini oluşturan fonksiyon
{
    int yolSatir, yolSutun; // Yolları kontrol ederken satır ve sütun değişikliklerinde kullanılacak değişkenlerin tanımı
    int i, j; // for döngüsünde kullanmak için tanımlanan değişkenler
    char oncekiHamle; // Daha önce geçtiğimiz yola geri dönmemek için kullanılacak değişken, D = Aşağı, U = Yukarı, R = Sağ, L = Sol
    char oynananTas; // Oynanacak taşın rengini (harfini) tutacak değişken
    oynananTas = oyunTahtasi[tasSatir][tasSutun]; // Fonksiyon sonunda taşı eski yerine koymak için oynananTas isimli değişkenle eski taşın renk (harf) bilgisini tutuyoruz.
    oyunTahtasi[tasSatir][tasSutun] = '_'; // Taşın bulunduğu koordinat '_' karakteri ile güncellenir. Bu sayede taşın oynanacağı noktadan taşın ilk konumuna kadar bir yol var mı diye kontrol yaparız.
    yolSatir = hamleSatir; // yol değişkenlerine hamle değişkenlerinin değerini atıyoruz.
    yolSutun = hamleSutun;
    oncekiHamle = 'x'; // Tanımsız olmaması için rastgele bir değer atıyoruz.
    while ((oyunTahtasi[hamleSatir][hamleSutun] != 'S') && (oyunTahtasi[tasSatir][tasSutun] != 'S')) // 'S' char'ının olduğu noktalar oynanabilecek hamleleri belirtmek için kullanılacak.
    {
        if ((oyunTahtasi[yolSatir-1][yolSutun] != '_') && ((oyunTahtasi[yolSatir-2][yolSutun] == '_') || (oyunTahtasi[yolSatir-2][yolSutun] == 'Y')) && (oncekiHamle != 'D')) // Yukarı yönde hamle var mı diye kontrol yapıyoruz.
        {
            oyunTahtasi[yolSatir][yolSutun] = 'Y'; // Daha önce geçtiğimiz değerleri kullanmak için boş yerleri 'Y' karakteri ile değiştiriyoruz.
            yolSatir -= 2; // Yukarı yönde hamle varsa oradaki boşluk yeni yol koordinatımız olur.
            oncekiHamle = 'U'; // Sonraki hamlede aşağı hamlesi yapmamak için oncekiHamle'yi U yaparız.
        }
        else if ((oyunTahtasi[yolSatir][yolSutun+1] != '_') && ((oyunTahtasi[yolSatir][yolSutun+2] == '_') || (oyunTahtasi[yolSatir][yolSutun+2] == 'Y'))&& (oncekiHamle != 'L')) // Sağ yönde hamle var mı diye kontrol yapıyoruz.
        {
            oyunTahtasi[yolSatir][yolSutun] = 'Y'; // Daha önce geçtiğimiz değerleri kullanmak için boş yerleri 'Y' karakteri ile değiştiriyoruz.
            yolSutun += 2; // Sağ yönde hamle varsa oradaki boşluk yeni yol koordinatımız olur.
            oncekiHamle = 'R'; // Sonraki hamlede sol hamlesi yapmamak için oncekiHamle'yi R yaparız.

        }
        else if ((oyunTahtasi[yolSatir+1][yolSutun] != '_') && ((oyunTahtasi[yolSatir+2][yolSutun] == '_') || (oyunTahtasi[yolSatir+2][yolSutun] == 'Y'))&& (oncekiHamle != 'U')) // Aşağı yönde hamle var mı diye kontrol yapıyoruz.
        {
            oyunTahtasi[yolSatir][yolSutun] = 'Y'; // Daha önce geçtiğimiz değerleri kullanmak için boş yerleri 'Y' karakteri ile değiştiriyoruz.
            yolSatir += 2; // Aşağı yönde hamle varsa oradaki boşluk yeni yol koordinatımız olur.
            oncekiHamle = 'D'; // Sonraki hamlede yukarı hamlesi yapmamak için oncekiHamle'yi D yaparız.
        }
        else if ((oyunTahtasi[yolSatir][yolSutun-1] != '_') && ((oyunTahtasi[yolSatir][yolSutun-2] == '_') || oyunTahtasi[yolSatir][yolSutun-2] == 'Y')&& (oncekiHamle != 'R')) // Sol yönde hamle var mı diye kontrol yapıyoruz.
        {
            oyunTahtasi[yolSatir][yolSutun] = 'Y'; // Daha önce geçtiğimiz değerleri kullanmak için boş yerleri 'Y' karakteri ile değiştiriyoruz.
            yolSutun -= 2;
            oncekiHamle = 'L'; // Sonraki hamlede sağ hamlesi yapmamak için oncekiHamle'yi L yaparız.
        }
        else // Bulunduğumuz nokta yapacak hiçbir hamle kalmadıysa bulunduğumuz noktaya 'S' karakterini koyup tekrar başa dönüp diğer yolları deniyoruz.
        {
            oyunTahtasi[yolSatir][yolSutun] = 'S';
            yolSatir = hamleSatir;
            yolSutun = hamleSutun;
            oncekiHamle = 'x'; // Sonraki sıfırdan kontrolde sıkıntı olmaması için önceki hamle değişkenini sıfırlıyoruz (Kontrolde olmayan bir değişken atıyoruz.).
        }
        if ((yolSatir == tasSatir) && (yolSutun == tasSutun)) // Taşın bulunduğu konuma gelip gelmediğimizin kontrolü, geldiysek yol üzerindeki taşları toplama işlemine başlarız.
        {
            while ((yolSatir != hamleSatir) || (yolSutun != hamleSutun)) // Hamlenin son noktasına gelene kadar yoldaki taşları toplamaya başlarız.
            {
                if ((oyunTahtasi[yolSatir][yolSutun+1] != '_') && (oyunTahtasi[yolSatir][yolSutun+2] == 'Y')) // En son hamle sol kontrolü olduğu için tersi sağ kontrolü ile başlarız.
                {
                    if (oyunTahtasi[yolSatir][yolSutun+1] == 'A') // Taşın rengine göre oyuncuya taş ekleme yapıyoruz.
                    {
                        anaoyuncu->tasA.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir][yolSutun+1] == 'B')
                    {
                        anaoyuncu->tasB.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir][yolSutun+1] == 'C')
                    {
                        anaoyuncu->tasC.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir][yolSutun+1] == 'D')
                    {
                        anaoyuncu->tasD.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir][yolSutun+1] == 'E')
                    {
                        anaoyuncu->tasE.tasSayisi += 1;
                    }
                    oyunTahtasi[yolSatir][yolSutun+1] = '_'; // Taşı oyuncuya ekledikten sonra taşı tahtadan kaldırıyoruz.
                    oyunTahtasi[yolSatir][yolSutun] = '_'; // En son bulunduğumuz konumdaki 'Y' karakterini siliyoruz.
                    yolSutun += 2; // Yeni sütun değerini kaydediyoruz.
                }
                else if ((oyunTahtasi[yolSatir-1][yolSutun] != '_') && (oyunTahtasi[yolSatir-2][yolSutun] == 'Y')) // Sondan bir önceki hamle aşağı kontrolü olduğu için tersi üst kontrolü ile devam ederiz.
                {
                    if (oyunTahtasi[yolSatir-1][yolSutun] == 'A') // Taşın rengine göre oyuncuya taş ekleme yapıyoruz.
                    {
                        anaoyuncu->tasA.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir-1][yolSutun] == 'B')
                    {
                        anaoyuncu->tasB.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir-1][yolSutun] == 'C')
                    {
                        anaoyuncu->tasC.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir-1][yolSutun] == 'D')
                    {
                        anaoyuncu->tasD.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir-1][yolSutun] == 'E')
                    {
                        anaoyuncu->tasE.tasSayisi += 1;
                    }
                    oyunTahtasi[yolSatir-1][yolSutun] = '_'; // Taşı oyuncuya ekledikten sonra taşı tahtadan kaldırıyoruz.
                    oyunTahtasi[yolSatir][yolSutun] = '_'; // En son bulunduğumuz konumdaki 'Y' karakterini siliyoruz.
                    yolSatir -= 2; // Yeni satır değerini kaydediyoruz.
                }
                else if ((oyunTahtasi[yolSatir][yolSutun-1] != '_') && (oyunTahtasi[yolSatir][yolSutun-2] == 'Y')) // Daha önceki hamle sağ kontrolü olduğu için tersi sol kontrolü ile devam ederiz.
                {
                    if (oyunTahtasi[yolSatir][yolSutun-1] == 'A') // Taşın rengine göre oyuncuya taş ekleme yapıyoruz.
                    {
                        anaoyuncu->tasA.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir][yolSutun-1] == 'B')
                    {
                        anaoyuncu->tasB.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir][yolSutun-1] == 'C')
                    {
                        anaoyuncu->tasC.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir][yolSutun-1] == 'D')
                    {
                        anaoyuncu->tasD.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir][yolSutun-1] == 'E')
                    {
                        anaoyuncu->tasE.tasSayisi += 1;
                    }
                    oyunTahtasi[yolSatir][yolSutun-1] = '_'; // Taşı oyuncuya ekledikten sonra taşı tahtadan kaldırıyoruz.
                    oyunTahtasi[yolSatir][yolSutun] = '_'; // En son bulunduğumuz konumdaki 'Y' karakterini siliyoruz.
                    yolSutun -= 2; // Yeni sütun değerini kaydediyoruz.
                }
                else if ((oyunTahtasi[yolSatir+1][yolSutun] != '_') && (oyunTahtasi[yolSatir+2][yolSutun] == 'Y')) // İlk hamle yukarı kontrolü olduğu için tersi aşağı kontrolü ile bitiririz.
                {
                    if (oyunTahtasi[yolSatir+1][yolSutun] == 'A') // Taşın rengine göre oyuncuya taş ekleme yapıyoruz.
                    {
                        anaoyuncu->tasA.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir+1][yolSutun] == 'B')
                    {
                        anaoyuncu->tasB.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir+1][yolSutun] == 'C')
                    {
                        anaoyuncu->tasC.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir+1][yolSutun] == 'D')
                    {
                        anaoyuncu->tasD.tasSayisi += 1;
                    }
                    else if (oyunTahtasi[yolSatir+1][yolSutun] == 'E')
                    {
                        anaoyuncu->tasE.tasSayisi += 1;
                    }
                    oyunTahtasi[yolSatir+1][yolSutun] = '_'; // Taşı oyuncuya ekledikten sonra taşı tahtadan kaldırıyoruz.
                    oyunTahtasi[yolSatir][yolSutun] = '_'; // En son bulunduğumuz konumdaki 'Y' karakterini siliyoruz.
                    yolSatir += 2; // Yeni satır değerini kaydediyoruz.
                }
            }
            oyunTahtasi[yolSatir][yolSutun] = 'S'; // while döngüsünden çıkmak için hamlenin olduğu hücreyi S karakteri ile güncelleriz.
        }
    }
    oyunTahtasi[yolSatir][yolSutun] = oynananTas; // Oyuncunun oynadığı taşı son (hamle) hücreye yerleştiriyoruz.
    while ((anaoyuncu->tasA.tasSayisi>0) && (anaoyuncu->tasB.tasSayisi>0) && (anaoyuncu->tasC.tasSayisi>0) && (anaoyuncu->tasD.tasSayisi>0) && (anaoyuncu->tasE.tasSayisi>0)) // Her renk taştan en az 1 tane varsa oyuncunun puan bölümüne ekleme yapılır.
    {
        anaoyuncu->puan += 1;
        anaoyuncu->tasA.tasSayisi -= 1;
        anaoyuncu->tasB.tasSayisi -= 1;
        anaoyuncu->tasC.tasSayisi -= 1;
        anaoyuncu->tasD.tasSayisi -= 1;
        anaoyuncu->tasE.tasSayisi -= 1;
    }
    anaoyuncu->fazlaTas = anaoyuncu->tasA.tasSayisi + anaoyuncu->tasB.tasSayisi + anaoyuncu->tasC.tasSayisi + anaoyuncu->tasD.tasSayisi + anaoyuncu->tasE.tasSayisi; // Puana dahil olmayan ve toplanan fazla taşların sayısı kaydediliyor.
    for (i = 2; i < (boyut+2); i++) // 'Y' ve 'S' değerlerine sahip hücreleri '_' karakteri ile değiştiriyoruz.
    {
        for (j = 2; j < (boyut+2); j++)
        {
            if ((oyunTahtasi[i][j] == 'S') || (oyunTahtasi[i][j] == 'Y'))
            {
                oyunTahtasi[i][j] = '_';
            }
        }
    }
    return oyunTahtasi; // Oyun tahtasının son hâlini değişkene atamak için döndürüyoruz.
}

void oyuncuVsOyuncu(int boyut, char *oyuncu1, char *oyuncu2) // Oyuncuya karşı oyuncu modu için fonksiyon
{
    oyuncu Oyuncu1, Oyuncu2, geciciOyuncu; // Oyun sırasında oyuncuların verilerini tutacak oyuncu türündeki değişkenlerin tanımı
    int sira = 0; // Oyuncuların sırayla oyunu oynaması için sira değişkeni, değerin 2 ile bölümünde kalan 0 ise ilk oyuncu, değil ise ikinci oyuncu sırasıdır.
    int i, j; // for ve while döngülerinde kullanmak için oluşturulan değişken(ler)
    int tasSatir, tasSutun, hamleSatir, hamleSutun; // Oyuncuların hamle yapmak için girecekleri koordinat bilgilerini tutacak değişkenler
    int menu; // Oyun içinde hamle yapma, undo/redo, kaydedip çıkma gibi işlemler için kullanılacak menünün while döngüsünde kullanılacak değişkeni
    int hamleOynama; // Kullanıcı geçersiz bir hamle girerse tekrar değer almak için oluşturulan while döngüsünden çıkmak için kullanılacak değişken
    int undoRedo; // Undo Redo işlemlerindeki menüde kullanılacak değişkenin tanımı
    char **ilkOyunTahtasi; // Oyun tahtasının ilk hâlini tutmak için kullanılacak char dizisi
    char **sonOyunTahtasi; // Oyun tahtasının son hâlini tutmak için kullanılacak char dizisi
    Oyuncu1.fazlaTas = 0; // oyuncu türündeki değişkenlerin içindeki verilere başlangıç değerleri verme
    Oyuncu1.puan = 0;
    Oyuncu1.tasA.tasRengi ='A';
    Oyuncu1.tasA.tasSayisi = 0;
    Oyuncu1.tasB.tasRengi ='B';
    Oyuncu1.tasB.tasSayisi = 0;
    Oyuncu1.tasC.tasRengi ='C';
    Oyuncu1.tasC.tasSayisi = 0;
    Oyuncu1.tasD.tasRengi ='D';
    Oyuncu1.tasD.tasSayisi = 0;
    Oyuncu1.tasE.tasRengi ='E';
    Oyuncu1.tasE.tasSayisi = 0;
    strcpy(Oyuncu1.isim, oyuncu1);
    Oyuncu2.fazlaTas = 0;
    Oyuncu2.puan = 0;
    Oyuncu2.tasA.tasRengi ='A';
    Oyuncu2.tasA.tasSayisi = 0;
    Oyuncu2.tasB.tasRengi ='B';
    Oyuncu2.tasB.tasSayisi = 0;
    Oyuncu2.tasC.tasRengi ='C';
    Oyuncu2.tasC.tasSayisi = 0;
    Oyuncu2.tasD.tasRengi ='D';
    Oyuncu2.tasD.tasSayisi = 0;
    Oyuncu2.tasE.tasRengi ='E';
    Oyuncu2.tasE.tasSayisi = 0;
    strcpy(Oyuncu2.isim, oyuncu2);
    geciciOyuncu.fazlaTas = 0;
    geciciOyuncu.puan = 0;
    geciciOyuncu.tasA.tasRengi ='A';
    geciciOyuncu.tasA.tasSayisi = 0;
    geciciOyuncu.tasB.tasRengi ='B';
    geciciOyuncu.tasB.tasSayisi = 0;
    geciciOyuncu.tasC.tasRengi ='C';
    geciciOyuncu.tasC.tasSayisi = 0;
    geciciOyuncu.tasD.tasRengi ='D';
    geciciOyuncu.tasD.tasSayisi = 0;
    geciciOyuncu.tasE.tasRengi ='E';
    geciciOyuncu.tasE.tasSayisi = 0;
    strcpy(geciciOyuncu.isim, "eskiVeri");
    sonOyunTahtasi = oyunTahtasiOlustur(boyut); // Oynayacağımız oyun tahtası oluşturup sonOyunTahtasi char dizisine atıyoruz.
    ilkOyunTahtasi = (char**)calloc((boyut+4), sizeof(char*)); // Oyun tahtasının ilk hâlini tutmak için kullanılacak ilkOyunTahtasi char dizisinin tanımı
    for (i = 0; i < (boyut+4); i++)
    {
        ilkOyunTahtasi[i] = (char*)calloc((boyut+4), sizeof(char));
    }
    while (oyunBittiMi(boyut, sonOyunTahtasi) == 0)
    {
        if ((sira%2) == 0) // sira değişkeninin 2 ile bölümünde kalan 0 ise ilk oyuncunun sırasıdır.
        {
            printf("\n%s oyuncusunun sırası!\n", Oyuncu1.isim);
            oyuncuBilgisiKopyala(&geciciOyuncu, Oyuncu1); // Oyuncu1'nin bilgilerini kaydetme, undo işleminde kullanılacak
        }
        else // Değilse ise ikinci oyuncunun sırasıdır.
        {
            printf("\n%s oyuncusunun sırası!\n", Oyuncu2.isim);
            oyuncuBilgisiKopyala(&geciciOyuncu, Oyuncu2); // Oyuncu2'nin bilgilerini kaydetme, undo işleminde kullanılacak
        }
        oyunTahtasiKopyala(boyut, ilkOyunTahtasi, sonOyunTahtasi); // Oyun tahtasının ilk hâlini tutmak için ilkOyunTahtasi değişkenine sonOyunTahtasi değişkeni bilgilerini atıyoruz. Undo, Redo işlemlerinde kullanılacak. 
        oyunTahtasiYazdir(boyut, sonOyunTahtasi, Oyuncu1, Oyuncu2);
        menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
        while (menu != 0) // Oyuncunun hamle yapmak ve kaydedip çıkmak arasında seçim yapmasına olanak veren menü
        {
            printf("\nYapmak istediğiniz işlemi seçiniz.\n1. Hamle Yap\n2. Kaydet ve Çık\nİşleminiz:"); // Kullanıcıdan yapmak istediği işlem için değer alma
            scanf("%d", &menu);
            if (menu == 1) // Kullanıcı 1 değerini girerse hamle yapmak istemektedir.
            {
                hamleOynama = 0;
                while(hamleOynama == 0)
                {
                    printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                    scanf("%d%d", &tasSatir, &tasSutun);
                    printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                    scanf("%d%d", &hamleSatir, &hamleSutun);
                    tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                    tasSutun += 1;
                    hamleSatir += 1;
                    hamleSutun += 1;
                    hamleOynama = 0;
                    if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                    {
                        if ((sira%2) == 0) // sira değişkeninin 2 ile bölümünden kalan 0 ise ilk oyuncunun sırasıdır, hamle ilk oyuncunundur.
                        {
                            sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                        }
                        else // Değilse sıra ikinci oyuncunundur, hamle ikinci oyuncunundur.
                        {
                            sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu2);
                        }
                        hamleOynama = 1;
                    }  
                    else
                    {
                        printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                    }
                }
                menu = 0;
            }
            else if (menu == 2) // Kullanıcı 2 değerini girerse kaydedip çıkmak istemektedir.
            {
                FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                fputs("P\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                fputs("F\n", kaydet); // oyuncunun ilk hamle hakkında olduğunu gösteren char kaydetme
                for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu2.puan, Oyuncu2.fazlaTas, Oyuncu2.tasA.tasSayisi, Oyuncu2.tasB.tasSayisi, Oyuncu2.tasC.tasSayisi, Oyuncu2.tasD.tasSayisi, Oyuncu2.tasE.tasSayisi, Oyuncu2.isim); // Oyuncu2'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                exit(-1); // Program sonlandırılır.
            }
            else // Kullanıcı 1 veya 2 dışında değer girdiyse yanlış değer girmiştir.
            {
                printf("\nLütfen menü için geçerli bir değer giriniz.\n");
                menu = 5;
            }
        }
        printf("\nOyun Tahtasının İlk Hâli:\n"); // Oyun Tahtasının ilk ve son hâllerini yazdırma
        oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, Oyuncu2);
        printf("\nOyun Tahtasının Son Hâli:\n");
        oyunTahtasiYazdir(boyut, sonOyunTahtasi, Oyuncu1, Oyuncu2);
        menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
        while (menu != 0)
        {
            printf("\nYapmak istediğiniz işlemi seçiniz.\n1. Turu Bitir\n2. Hamleyi Geri Al\n3. Kaydet ve Çık\nİşleminiz:"); // Kullanıcıdan yapmak istediği işlem için değer alma
            scanf("%d", &menu);
            if (menu == 1) // Kullanıcı 1 değerini girerse sonraki oyuncu geçilir.
            {
                menu = 0;
                printf("\nSonraki oyuncuya geçiliyor...\n");
            }
            else if (menu == 2) // Kullanıcı 2 değerini girerse hamleyi geri alma işlemine geçilir.
            {
                printf("\nOyun Tahtasının İlk Hâli:\n");
                oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, Oyuncu2);
                undoRedo = 5;
                while (undoRedo != 0)
                {
                    printf("\nYapmak istediğiniz işlemi seçiniz.\n1.Yeni Hamle Yap\n2.Eski Hamleyi Yap.\n3.Kaydet ve Çık\nİşleminiz:");
                    scanf("%d", &undoRedo);
                    if (undoRedo == 1) // Kullanıcı 1 değerini girdiyse yeni hamle yapmak istemektedir.
                    {
                        hamleOynama = 0;
                        while(hamleOynama == 0)
                        {
                            printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                            scanf("%d%d", &tasSatir, &tasSutun);
                            printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                            scanf("%d%d", &hamleSatir, &hamleSutun);
                            tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                            tasSutun += 1;
                            hamleSatir += 1;
                            hamleSutun += 1;
                            hamleOynama = 0;
                            oyunTahtasiKopyala(boyut, sonOyunTahtasi, ilkOyunTahtasi); // ilkOyunTahtasi dizisindeki değerleri sonOyunTahtasi dizisine kopyalarız.
                            if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                            {
                                if ((sira%2) == 0) // sira değişkeninin 2 ile bölümünden kalan 0 ise ilk oyuncunun sırasıdır, hamle ilk oyuncunundur.
                                {
                                    oyuncuBilgisiKopyala(&Oyuncu1, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                    sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                                }
                                else // Değilse sıra ikinci oyuncunundur, hamle ikinci oyuncunundur.
                                {
                                    oyuncuBilgisiKopyala(&Oyuncu2, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                    sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu2);
                                }
                                hamleOynama = 1;
                            }  
                            else
                            {
                                printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                            }
                        }
                        undoRedo = 0; // Menüden çıkmak için 0 yaparız.
                    }
                    else if (undoRedo == 2) // Kullanıcı 2 değerini girdiyse eski hamlesini istemektedir.
                    {
                        undoRedo = 0; // Ek işleme gerek yoktur. sonOyunTahtasi matrisinde eski hamle vardır. 0 yapıp çıkarız.
                    }
                    else if (undoRedo == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
                    {
                        FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                        kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                        fputs("P\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                        fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                        fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                        fputs("R\n", kaydet); // oyuncunun Redo menüsünde olduğunu gösteren char kaydetme
                        for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                        {
                            for (j = 0; j < (boyut+4); j++)
                            {
                                fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                            }
                            fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                        }
                        for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                        {
                            for (j = 0; j < (boyut+4); j++)
                            {
                                fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                            }
                            fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                        }
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu2.puan, Oyuncu2.fazlaTas, Oyuncu2.tasA.tasSayisi, Oyuncu2.tasB.tasSayisi, Oyuncu2.tasC.tasSayisi, Oyuncu2.tasD.tasSayisi, Oyuncu2.tasE.tasSayisi, Oyuncu2.isim); // Oyuncu2'in bilgilerini kaydetme
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                        fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                        exit(-1); // Program sonlandırılır.
                    }
                }
                menu = 0;
            }
            else if (menu == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
            {
                FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                fputs("P\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                fputs("U\n", kaydet); // oyuncunun Undo menüsünde olduğunu gösteren char kaydetme
                for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu2.puan, Oyuncu2.fazlaTas, Oyuncu2.tasA.tasSayisi, Oyuncu2.tasB.tasSayisi, Oyuncu2.tasC.tasSayisi, Oyuncu2.tasD.tasSayisi, Oyuncu2.tasE.tasSayisi, Oyuncu2.isim); // Oyuncu2'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                exit(-1); // Program sonlandırılır.
            }
            else // 1,2 ve 3 dışında değer girildiyse kullanıcı hatalı değer girmiştir.
            {
                menu = 5;
                printf("\nLütfen geçerli bir menü değeri giriniz.\n");
            }
        }
        sira += 1; // Turun sonraki oyuncuya geçmesi için sira değişkeni 1 artar.
    }
    printf(RED "\nOYUN BİTMİŞTİR!\n" RESET);
    skorTablosuYazdir(Oyuncu1, Oyuncu2);
}

void oyuncuVsOyuncuDevam() // Kaydedilmiş oyuncuVsOyuncu moduna devam için fonksiyon
{
    oyuncu Oyuncu1, Oyuncu2, geciciOyuncu; // Oyun sırasında oyuncuların verilerini tutacak oyuncu türündeki değişkenlerin tanımı
    int sira = 0; // Oyuncuların sırayla oyunu oynaması için sira değişkeni, değerin 2 ile bölümünde kalan 0 ise ilk oyuncu, değil ise ikinci oyuncu sırasıdır.
    int i, j; // for ve while döngülerinde kullanmak için oluşturulan değişken(ler)
    int tasSatir, tasSutun, hamleSatir, hamleSutun; // Oyuncuların hamle yapmak için girecekleri koordinat bilgilerini tutacak değişkenler
    int menu; // Oyun içinde hamle yapma, undo/redo, kaydedip çıkma gibi işlemler için kullanılacak menünün while döngüsünde kullanılacak değişkeni
    int hamleOynama; // Kullanıcı geçersiz bir hamle girerse tekrar değer almak için oluşturulan while döngüsünden çıkmak için kullanılacak değişken
    int undoRedo; // Undo Redo işlemlerindeki menüde kullanılacak değişkenin tanımı
    int boyut; // Boyut bilgisini almak için değişken
    char **ilkOyunTahtasi; // Oyun tahtasının ilk hâlini tutmak için kullanılacak char dizisi
    char **sonOyunTahtasi; // Oyun tahtasının son hâlini tutmak için kullanılacak char dizisi
    char hangiMenu; // Oyuncunun ilk hamlede mi, undo redo işlemlerindeki menülerden hangisinde olduğunu tutan değişken;
    FILE *oku; // skippity.txt dosyasını okumak için oluşturulan değişken
    int satir = 1; // Dosya okumada kaçıncı satırda olduğumuzu gösteren değişken
    char karakter; // Dosyadaki karakterleri okumak için değişken
    oku = fopen("skippity.txt", "r"); // oku değişkeninde skippity.txt dosyasınını okuma modunda açıyoruz.
    while (fscanf(oku, "%c", &karakter) != EOF) // Dosyanın sonuna gelene kadar okuma yapmak için while döngüsü
    {
        if (satir == 1) // İlk satırda bulunuyorsak ikinci ve üçüncü satırdaki boyut ve sira değişkenlerini okuyabilirim.
        {
            fscanf(oku, "%d\n", &boyut); // boyut değişkeni için değer atama;
            fscanf(oku, "%d\n", &sira); // sira değişkeni için değer atama;
            satir += 3; // İki satır okuduğumuz ve ilk satırı atladığımız için satir değişkeni 3 artar.
        }
        if (satir == 4) // 4. satırda oyuncunun hangi menüde olduğu bilgisi tutulur.
        {
            fscanf(oku, "%c\n", &hangiMenu); // hangiMenu değişkeni için değer atama
            satir += 1; // Bir satır okuduğumuz için satir değişkeni 1 artar.
        }
        if (satir == 5) // 5. satırdan ilkOyunTahtasi ve sonOyunTahtasi char dizisi bilgisi tutulur.
        {
            ilkOyunTahtasi = (char**)calloc((boyut+4), sizeof(char*)); // ilkOyunTahtasi char dizisinin boyut bilgisinin tanımlanması
            for (i = 0; i < (boyut+4); i++)
            {
                ilkOyunTahtasi[i] = (char*)calloc((boyut+4), sizeof(char));
            }
            sonOyunTahtasi = (char**)calloc((boyut+4), sizeof(char*)); // sonOyunTahtasi char dizisinin boyut bilgsinin tanımlanması
            for (i = 0; i < (boyut+4); i++)
            {
                sonOyunTahtasi[i] = (char*)calloc((boyut+4), sizeof(char));
            }
            for (i = 0; i < (boyut+4); i++) // İç içe iki for döngüsünde ilkOyunTahtasi char dizileri için değişkenler alma
            {
                for (j = 0; j < (boyut+4); j++)
                {
                    if (j != (boyut+3)) // Satırın son elemanına gelmediysek \n karakteri olmadan karakter okuruz.
                    {
                        fscanf(oku, "%c", &ilkOyunTahtasi[i][j]);
                    }
                    else // Satırın son elemanına geldiysek \n karakteri ile karakteri okuyup sonraki satıra geçeriz.
                    {
                        fscanf(oku, "%c\n", &ilkOyunTahtasi[i][j]);
                    }
                }
            }
            for (i = 0; i < (boyut+4); i++) // İç içe iki for döngüsünde sonOyunTahtasi char dizileri için değişkenler alma
            {
                for (j = 0; j < (boyut+4); j++)
                {
                    if (j != (boyut+3)) // Satırın son elemanına gelmediysek \n karakteri olmadan karakter okuruz.
                    {
                        fscanf(oku, "%c", &sonOyunTahtasi[i][j]);
                    }
                    else // Satırın son elemanına geldiysek \n karakteri ile karakteri okuyup sonraki satıra geçeriz.
                    {
                        fscanf(oku, "%c\n", &sonOyunTahtasi[i][j]);
                    }
                }
            }
            satir += (2*(boyut+4)); // İki tane (boyut+4) boyutunda kare matris okuğumuz için satır sayısı 2*(boyut+4) kadar artmıştır.
        }
        if (satir == (5+(2*(boyut+4)))) // Oyun tahtalarını da okuduktan sonra geriye oyuncu türündeki değişkenlerin verileri kalmıştır.
        {
            fscanf(oku, "%d\n", &Oyuncu1.puan); // Oyuncu1 için her satırdaki veriyi tek tek okuruz.
            fscanf(oku, "%d\n", &Oyuncu1.fazlaTas);
            fscanf(oku, "%d\n", &Oyuncu1.tasA.tasSayisi);
            fscanf(oku, "%d\n", &Oyuncu1.tasB.tasSayisi);
            fscanf(oku, "%d\n", &Oyuncu1.tasC.tasSayisi);
            fscanf(oku, "%d\n", &Oyuncu1.tasD.tasSayisi);
            fscanf(oku, "%d\n", &Oyuncu1.tasE.tasSayisi);
            fscanf(oku, "%s\n", Oyuncu1.isim);
            fscanf(oku, "%d\n", &Oyuncu2.puan); // Oyuncu2 için her satırdaki veriyi tek tek okuruz.
            fscanf(oku, "%d\n", &Oyuncu2.fazlaTas);
            fscanf(oku, "%d\n", &Oyuncu2.tasA.tasSayisi);
            fscanf(oku, "%d\n", &Oyuncu2.tasB.tasSayisi);
            fscanf(oku, "%d\n", &Oyuncu2.tasC.tasSayisi);
            fscanf(oku, "%d\n", &Oyuncu2.tasD.tasSayisi);
            fscanf(oku, "%d\n", &Oyuncu2.tasE.tasSayisi);
            fscanf(oku, "%s\n", Oyuncu2.isim);
            fscanf(oku, "%d\n", &geciciOyuncu.puan); // eskiVeri için her satırdaki veriyi tek tek okuruz.
            fscanf(oku, "%d\n", &geciciOyuncu.fazlaTas);
            fscanf(oku, "%d\n", &geciciOyuncu.tasA.tasSayisi);
            fscanf(oku, "%d\n", &geciciOyuncu.tasB.tasSayisi);
            fscanf(oku, "%d\n", &geciciOyuncu.tasC.tasSayisi);
            fscanf(oku, "%d\n", &geciciOyuncu.tasD.tasSayisi);
            fscanf(oku, "%d\n", &geciciOyuncu.tasE.tasSayisi);
            fscanf(oku, "%s\n", geciciOyuncu.isim);
            satir += 1; // Değerleri aldıktan sonra bir daha bu veri alma işlemini yapmamak için satir değişkeni 1 artırma
        }
    }
    fclose(oku); // oku değişkeninde skippity.txt dosyasını açıp okuduktan sonra kapatma
    if (hangiMenu == 'F') // hangiMenu değeri F ise oyuncu ilk hamlesini yapıyordur.
    {
        if ((sira%2) == 0) // sira değişkeninin 2 ile bölümünde kalan 0 ise ilk oyuncunun sırasıdır.
        {
            printf("\n%s oyuncusunun sırası!\n", Oyuncu1.isim);
            oyuncuBilgisiKopyala(&geciciOyuncu, Oyuncu1); // Oyuncu1'nin bilgilerini kaydetme, undo işleminde kullanılacak
        }
        else // Değilse ise ikinci oyuncunun sırasıdır.
        {
            printf("\n%s oyuncusunun sırası!\n", Oyuncu2.isim);
            oyuncuBilgisiKopyala(&geciciOyuncu, Oyuncu2); // Oyuncu2'nin bilgilerini kaydetme, undo işleminde kullanılacak
        }
        oyunTahtasiYazdir(boyut, sonOyunTahtasi, Oyuncu1, Oyuncu2);
        menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
        while (menu != 0) // Oyuncunun hamle yapmak ve kaydedip çıkmak arasında seçim yapmasına olanak veren menü
        {
            printf("\nYapmak istediğiniz işlemi seçiniz.\n1. Hamle Yap\n2. Kaydet ve Çık\nİşleminiz:"); // Kullanıcıdan yapmak istediği işlem için değer alma
            scanf("%d", &menu);
            if (menu == 1) // Kullanıcı 1 değerini girerse hamle yapmak istemektedir.
            {
                hamleOynama = 0;
                while(hamleOynama == 0)
                {
                    printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                    scanf("%d%d", &tasSatir, &tasSutun);
                    printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                    scanf("%d%d", &hamleSatir, &hamleSutun);
                    tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                    tasSutun += 1;
                    hamleSatir += 1;
                    hamleSutun += 1;
                    hamleOynama = 0;
                    if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                    {
                        if ((sira%2) == 0) // sira değişkeninin 2 ile bölümünden kalan 0 ise ilk oyuncunun sırasıdır, hamle ilk oyuncunundur.
                        {
                            sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                        }
                        else // Değilse sıra ikinci oyuncunundur, hamle ikinci oyuncunundur.
                        {
                            sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu2);
                        }
                        hamleOynama = 1;
                    }  
                    else
                    {
                        printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                    }
                }
                menu = 0;
            }
            else if (menu == 2) // Kullanıcı 2 değerini girerse kaydedip çıkmak istemektedir.
            {
                FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                fputs("P\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                fputs("F\n", kaydet); // oyuncunun ilk hamle hakkında olduğunu gösteren char kaydetme
                for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu2.puan, Oyuncu2.fazlaTas, Oyuncu2.tasA.tasSayisi, Oyuncu2.tasB.tasSayisi, Oyuncu2.tasC.tasSayisi, Oyuncu2.tasD.tasSayisi, Oyuncu2.tasE.tasSayisi, Oyuncu2.isim); // Oyuncu2'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                exit(-1); // Program sonlandırılır.
            }
            else // Kullanıcı 1 veya 2 dışında değer girdiyse yanlış değer girmiştir.
            {
                printf("\nLütfen menü için geçerli bir değer giriniz.\n");
                menu = 5;
            }
        }
        printf("\nOyun Tahtasının İlk Hâli:\n"); // Oyun Tahtasının ilk ve son hâllerini yazdırma
        oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, Oyuncu2);
        printf("\nOyun Tahtasının Son Hâli:\n");
        oyunTahtasiYazdir(boyut, sonOyunTahtasi, Oyuncu1, Oyuncu2);
        menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
        while (menu != 0)
        {
            printf("\nYapmak istediğiniz işlemi seçiniz.\n1. Turu Bitir\n2. Hamleyi Geri Al\n3. Kaydet ve Çık\nİşleminiz:"); // Kullanıcıdan yapmak istediği işlem için değer alma
            scanf("%d", &menu);
            if (menu == 1) // Kullanıcı 1 değerini girerse sonraki oyuncu geçilir.
            {
                menu = 0;
                printf("\nSonraki oyuncuya geçiliyor...\n");
            }
            else if (menu == 2) // Kullanıcı 2 değerini girerse hamleyi geri alma işlemine geçilir.
            {
                printf("\nOyun Tahtasının İlk Hâli:\n");
                oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, Oyuncu2);
                undoRedo = 5;
                while (undoRedo != 0)
                {
                    printf("\nYapmak istediğiniz işlemi seçiniz.\n1.Yeni Hamle Yap\n2.Eski Hamleyi Yap.\n3.Kaydet ve Çık\nİşleminiz:");
                    scanf("%d", &undoRedo);
                    if (undoRedo == 1) // Kullanıcı 1 değerini girdiyse yeni hamle yapmak istemektedir.
                    {
                        hamleOynama = 0;
                        while(hamleOynama == 0)
                        {
                            printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                            scanf("%d%d", &tasSatir, &tasSutun);
                            printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                            scanf("%d%d", &hamleSatir, &hamleSutun);
                            tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                            tasSutun += 1;
                            hamleSatir += 1;
                            hamleSutun += 1;
                            hamleOynama = 0;
                            oyunTahtasiKopyala(boyut, sonOyunTahtasi, ilkOyunTahtasi); // ilkOyunTahtasi dizisindeki değerleri sonOyunTahtasi dizisine kopyalarız.
                            if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                            {
                                if ((sira%2) == 0) // sira değişkeninin 2 ile bölümünden kalan 0 ise ilk oyuncunun sırasıdır, hamle ilk oyuncunundur.
                                {
                                    oyuncuBilgisiKopyala(&Oyuncu1, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                    sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                                }
                                else // Değilse sıra ikinci oyuncunundur, hamle ikinci oyuncunundur.
                                {
                                    oyuncuBilgisiKopyala(&Oyuncu2, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                    sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu2);
                                }
                                hamleOynama = 1;
                            }  
                            else
                            {
                                printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                            }
                        }
                        undoRedo = 0; // Menüden çıkmak için 0 yaparız.
                    }
                    else if (undoRedo == 2) // Kullanıcı 2 değerini girdiyse eski hamlesini istemektedir.
                    {
                        undoRedo = 0; // Ek işleme gerek yoktur. sonOyunTahtasi matrisinde eski hamle vardır. 0 yapıp çıkarız.
                    }
                    else if (undoRedo == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
                    {
                        FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                        kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                        fputs("P\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                        fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                        fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                        fputs("R\n", kaydet); // oyuncunun Redo menüsünde olduğunu gösteren char kaydetme
                        for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                        {
                            for (j = 0; j < (boyut+4); j++)
                            {
                                fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                            }
                            fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                        }
                        for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                        {
                            for (j = 0; j < (boyut+4); j++)
                            {
                                fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                            }
                            fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                        }
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu2.puan, Oyuncu2.fazlaTas, Oyuncu2.tasA.tasSayisi, Oyuncu2.tasB.tasSayisi, Oyuncu2.tasC.tasSayisi, Oyuncu2.tasD.tasSayisi, Oyuncu2.tasE.tasSayisi, Oyuncu2.isim); // Oyuncu2'in bilgilerini kaydetme
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                        fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                        exit(-1); // Program sonlandırılır.
                    }
                }
                menu = 0;
            }
            else if (menu == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
            {
                FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                fputs("P\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                fputs("U\n", kaydet); // oyuncunun Undo menüsünde olduğunu gösteren char kaydetme
                for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu2.puan, Oyuncu2.fazlaTas, Oyuncu2.tasA.tasSayisi, Oyuncu2.tasB.tasSayisi, Oyuncu2.tasC.tasSayisi, Oyuncu2.tasD.tasSayisi, Oyuncu2.tasE.tasSayisi, Oyuncu2.isim); // Oyuncu2'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                exit(-1); // Program sonlandırılır.
            }
            else // 1,2 ve 3 dışında değer girildiyse kullanıcı hatalı değer girmiştir.
            {
                menu = 5;
                printf("\nLütfen geçerli bir menü değeri giriniz.\n");
            }
        }
        sira += 1; // Turun sonraki oyuncuya geçmesi için sira değişkeni 1 artar.
    }
    else if (hangiMenu == 'U') // hangiMenu değeri U ise Undo menüsündedir.
    {
        printf("\nOyun Tahtasının İlk Hâli:\n"); // Oyun Tahtasının ilk ve son hâllerini yazdırma
        oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, Oyuncu2);
        printf("\nOyun Tahtasının Son Hâli:\n");
        oyunTahtasiYazdir(boyut, sonOyunTahtasi, Oyuncu1, Oyuncu2);
        menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
        while (menu != 0)
        {
            printf("\nYapmak istediğiniz işlemi seçiniz.\n1. Turu Bitir\n2. Hamleyi Geri Al\n3. Kaydet ve Çık\nİşleminiz:"); // Kullanıcıdan yapmak istediği işlem için değer alma
            scanf("%d", &menu);
            if (menu == 1) // Kullanıcı 1 değerini girerse sonraki oyuncu geçilir.
            {
                menu = 0;
                printf("\nSonraki oyuncuya geçiliyor...\n");
            }
            else if (menu == 2) // Kullanıcı 2 değerini girerse hamleyi geri alma işlemine geçilir.
            {
                printf("\nOyun Tahtasının İlk Hâli:\n");
                oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, Oyuncu2);
                undoRedo = 5;
                while (undoRedo != 0)
                {
                    printf("\nYapmak istediğiniz işlemi seçiniz.\n1.Yeni Hamle Yap\n2.Eski Hamleyi Yap.\n3.Kaydet ve Çık\nİşleminiz:");
                    scanf("%d", &undoRedo);
                    if (undoRedo == 1) // Kullanıcı 1 değerini girdiyse yeni hamle yapmak istemektedir.
                    {
                        hamleOynama = 0;
                        while(hamleOynama == 0)
                        {
                            printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                            scanf("%d%d", &tasSatir, &tasSutun);
                            printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                            scanf("%d%d", &hamleSatir, &hamleSutun);
                            tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                            tasSutun += 1;
                            hamleSatir += 1;
                            hamleSutun += 1;
                            hamleOynama = 0;
                            oyunTahtasiKopyala(boyut, sonOyunTahtasi, ilkOyunTahtasi); // ilkOyunTahtasi dizisindeki değerleri sonOyunTahtasi dizisine kopyalarız.
                            if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                            {
                                if ((sira%2) == 0) // sira değişkeninin 2 ile bölümünden kalan 0 ise ilk oyuncunun sırasıdır, hamle ilk oyuncunundur.
                                {
                                    oyuncuBilgisiKopyala(&Oyuncu1, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                    sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                                }
                                else // Değilse sıra ikinci oyuncunundur, hamle ikinci oyuncunundur.
                                {
                                    oyuncuBilgisiKopyala(&Oyuncu2, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                    sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu2);
                                }
                                hamleOynama = 1;
                            }  
                            else
                            {
                                printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                            }
                        }
                        undoRedo = 0; // Menüden çıkmak için 0 yaparız.
                    }
                    else if (undoRedo == 2) // Kullanıcı 2 değerini girdiyse eski hamlesini istemektedir.
                    {
                        undoRedo = 0; // Ek işleme gerek yoktur. sonOyunTahtasi matrisinde eski hamle vardır. 0 yapıp çıkarız.
                    }
                    else if (undoRedo == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
                    {
                        FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                        kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                        fputs("P\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                        fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                        fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                        fputs("R\n", kaydet); // oyuncunun Redo menüsünde olduğunu gösteren char kaydetme
                        for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                        {
                            for (j = 0; j < (boyut+4); j++)
                            {
                                fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                            }
                            fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                        }
                        for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                        {
                            for (j = 0; j < (boyut+4); j++)
                            {
                                fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                            }
                            fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                        }
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu2.puan, Oyuncu2.fazlaTas, Oyuncu2.tasA.tasSayisi, Oyuncu2.tasB.tasSayisi, Oyuncu2.tasC.tasSayisi, Oyuncu2.tasD.tasSayisi, Oyuncu2.tasE.tasSayisi, Oyuncu2.isim); // Oyuncu2'in bilgilerini kaydetme
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                        fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                        exit(-1); // Program sonlandırılır.
                    }
                }
                menu = 0;
            }
            else if (menu == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
            {
                FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                fputs("P\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                fputs("U\n", kaydet); // oyuncunun Undo menüsünde olduğunu gösteren char kaydetme
                for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu2.puan, Oyuncu2.fazlaTas, Oyuncu2.tasA.tasSayisi, Oyuncu2.tasB.tasSayisi, Oyuncu2.tasC.tasSayisi, Oyuncu2.tasD.tasSayisi, Oyuncu2.tasE.tasSayisi, Oyuncu2.isim); // Oyuncu2'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                exit(-1); // Program sonlandırılır.
            }
            else // 1,2 ve 3 dışında değer girildiyse kullanıcı hatalı değer girmiştir.
            {
                menu = 5;
                printf("\nLütfen geçerli bir menü değeri giriniz.\n");
            }
        }
        sira += 1; // Turun sonraki oyuncuya geçmesi için sira değişkeni 1 artar.
    }
    else if (hangiMenu == 'R') // hangiMenü değeri R ise Redo menüsündedir.
    {
        menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
        while (menu != 0)
        {
            menu = 2;
            if (menu == 1) // Kullanıcı 1 değerini girerse sonraki oyuncu geçilir.
            {
                menu = 0;
                printf("\nSonraki oyuncuya geçiliyor...\n");
            }
            else if (menu == 2) // Kullanıcı 2 değerini girerse hamleyi geri alma işlemine geçilir.
            {
                printf("\nOyun Tahtasının İlk Hâli:\n");
                oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, Oyuncu2);
                undoRedo = 5;
                while (undoRedo != 0)
                {
                    printf("\nYapmak istediğiniz işlemi seçiniz.\n1.Yeni Hamle Yap\n2.Eski Hamleyi Yap.\n3.Kaydet ve Çık\nİşleminiz:");
                    scanf("%d", &undoRedo);
                    if (undoRedo == 1) // Kullanıcı 1 değerini girdiyse yeni hamle yapmak istemektedir.
                    {
                        hamleOynama = 0;
                        while(hamleOynama == 0)
                        {
                            printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                            scanf("%d%d", &tasSatir, &tasSutun);
                            printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                            scanf("%d%d", &hamleSatir, &hamleSutun);
                            tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                            tasSutun += 1;
                            hamleSatir += 1;
                            hamleSutun += 1;
                            hamleOynama = 0;
                            oyunTahtasiKopyala(boyut, sonOyunTahtasi, ilkOyunTahtasi); // ilkOyunTahtasi dizisindeki değerleri sonOyunTahtasi dizisine kopyalarız.
                            if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                            {
                                if ((sira%2) == 0) // sira değişkeninin 2 ile bölümünden kalan 0 ise ilk oyuncunun sırasıdır, hamle ilk oyuncunundur.
                                {
                                    oyuncuBilgisiKopyala(&Oyuncu1, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                    sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                                }
                                else // Değilse sıra ikinci oyuncunundur, hamle ikinci oyuncunundur.
                                {
                                    oyuncuBilgisiKopyala(&Oyuncu2, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                    sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu2);
                                }
                                hamleOynama = 1;
                            }  
                            else
                            {
                                printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                            }
                        }
                        undoRedo = 0; // Menüden çıkmak için 0 yaparız.
                    }
                    else if (undoRedo == 2) // Kullanıcı 2 değerini girdiyse eski hamlesini istemektedir.
                    {
                        undoRedo = 0; // Ek işleme gerek yoktur. sonOyunTahtasi matrisinde eski hamle vardır. 0 yapıp çıkarız.
                    }
                    else if (undoRedo == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
                    {
                        FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                        kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                        fputs("P\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                        fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                        fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                        fputs("R\n", kaydet); // oyuncunun Redo menüsünde olduğunu gösteren char kaydetme
                        for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                        {
                            for (j = 0; j < (boyut+4); j++)
                            {
                                fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                            }
                            fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                        }
                        for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                        {
                            for (j = 0; j < (boyut+4); j++)
                            {
                                fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                            }
                            fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                        }
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu2.puan, Oyuncu2.fazlaTas, Oyuncu2.tasA.tasSayisi, Oyuncu2.tasB.tasSayisi, Oyuncu2.tasC.tasSayisi, Oyuncu2.tasD.tasSayisi, Oyuncu2.tasE.tasSayisi, Oyuncu2.isim); // Oyuncu2'in bilgilerini kaydetme
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                        fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                        exit(-1); // Program sonlandırılır.
                    }
                }
                menu = 0;
            }
            else if (menu == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
            {
                FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                fputs("P\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                fputs("U\n", kaydet); // oyuncunun Undo menüsünde olduğunu gösteren char kaydetme
                for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu2.puan, Oyuncu2.fazlaTas, Oyuncu2.tasA.tasSayisi, Oyuncu2.tasB.tasSayisi, Oyuncu2.tasC.tasSayisi, Oyuncu2.tasD.tasSayisi, Oyuncu2.tasE.tasSayisi, Oyuncu2.isim); // Oyuncu2'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                exit(-1); // Program sonlandırılır.
            }
            else // 1,2 ve 3 dışında değer girildiyse kullanıcı hatalı değer girmiştir.
            {
                menu = 5;
                printf("\nLütfen geçerli bir menü değeri giriniz.\n");
            }
        }
        sira += 1; // Turun sonraki oyuncuya geçmesi için sira değişkeni 1 artar.
    }
    while (oyunBittiMi(boyut, sonOyunTahtasi) == 0)
    {
        if ((sira%2) == 0) // sira değişkeninin 2 ile bölümünde kalan 0 ise ilk oyuncunun sırasıdır.
        {
            printf("\n%s oyuncusunun sırası!\n", Oyuncu1.isim);
            oyuncuBilgisiKopyala(&geciciOyuncu, Oyuncu1); // Oyuncu1'nin bilgilerini kaydetme, undo işleminde kullanılacak
        }
        else // Değilse ise ikinci oyuncunun sırasıdır.
        {
            printf("\n%s oyuncusunun sırası!\n", Oyuncu2.isim);
            oyuncuBilgisiKopyala(&geciciOyuncu, Oyuncu2); // Oyuncu2'nin bilgilerini kaydetme, undo işleminde kullanılacak
        }
        oyunTahtasiKopyala(boyut, ilkOyunTahtasi, sonOyunTahtasi); // Oyun tahtasının ilk hâlini tutmak için ilkOyunTahtasi değişkenine sonOyunTahtasi değişkeni bilgilerini atıyoruz. Undo, Redo işlemlerinde kullanılacak. 
        oyunTahtasiYazdir(boyut, sonOyunTahtasi, Oyuncu1, Oyuncu2);
        menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
        while (menu != 0) // Oyuncunun hamle yapmak ve kaydedip çıkmak arasında seçim yapmasına olanak veren menü
        {
            printf("\nYapmak istediğiniz işlemi seçiniz.\n1. Hamle Yap\n2. Kaydet ve Çık\nİşleminiz:"); // Kullanıcıdan yapmak istediği işlem için değer alma
            scanf("%d", &menu);
            if (menu == 1) // Kullanıcı 1 değerini girerse hamle yapmak istemektedir.
            {
                hamleOynama = 0;
                while(hamleOynama == 0)
                {
                    printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                    scanf("%d%d", &tasSatir, &tasSutun);
                    printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                    scanf("%d%d", &hamleSatir, &hamleSutun);
                    tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                    tasSutun += 1;
                    hamleSatir += 1;
                    hamleSutun += 1;
                    hamleOynama = 0;
                    if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                    {
                        if ((sira%2) == 0) // sira değişkeninin 2 ile bölümünden kalan 0 ise ilk oyuncunun sırasıdır, hamle ilk oyuncunundur.
                        {
                            sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                        }
                        else // Değilse sıra ikinci oyuncunundur, hamle ikinci oyuncunundur.
                        {
                            sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu2);
                        }
                        hamleOynama = 1;
                    }  
                    else
                    {
                        printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                    }
                }
                menu = 0;
            }
            else if (menu == 2) // Kullanıcı 2 değerini girerse kaydedip çıkmak istemektedir.
            {
                FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                fputs("P\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                fputs("F\n", kaydet); // oyuncunun ilk hamle hakkında olduğunu gösteren char kaydetme
                for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu2.puan, Oyuncu2.fazlaTas, Oyuncu2.tasA.tasSayisi, Oyuncu2.tasB.tasSayisi, Oyuncu2.tasC.tasSayisi, Oyuncu2.tasD.tasSayisi, Oyuncu2.tasE.tasSayisi, Oyuncu2.isim); // Oyuncu2'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                exit(-1); // Program sonlandırılır.
            }
            else // Kullanıcı 1 veya 2 dışında değer girdiyse yanlış değer girmiştir.
            {
                printf("\nLütfen menü için geçerli bir değer giriniz.\n");
                menu = 5;
            }
        }
        printf("\nOyun Tahtasının İlk Hâli:\n"); // Oyun Tahtasının ilk ve son hâllerini yazdırma
        oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, Oyuncu2);
        printf("\nOyun Tahtasının Son Hâli:\n");
        oyunTahtasiYazdir(boyut, sonOyunTahtasi, Oyuncu1, Oyuncu2);
        menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
        while (menu != 0)
        {
            printf("\nYapmak istediğiniz işlemi seçiniz.\n1. Turu Bitir\n2. Hamleyi Geri Al\n3. Kaydet ve Çık\nİşleminiz:"); // Kullanıcıdan yapmak istediği işlem için değer alma
            scanf("%d", &menu);
            if (menu == 1) // Kullanıcı 1 değerini girerse sonraki oyuncu geçilir.
            {
                menu = 0;
                printf("\nSonraki oyuncuya geçiliyor...\n");
            }
            else if (menu == 2) // Kullanıcı 2 değerini girerse hamleyi geri alma işlemine geçilir.
            {
                printf("\nOyun Tahtasının İlk Hâli:\n");
                oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, Oyuncu2);
                undoRedo = 5;
                while (undoRedo != 0)
                {
                    printf("\nYapmak istediğiniz işlemi seçiniz.\n1.Yeni Hamle Yap\n2.Eski Hamleyi Yap.\n3.Kaydet ve Çık\nİşleminiz:");
                    scanf("%d", &undoRedo);
                    if (undoRedo == 1) // Kullanıcı 1 değerini girdiyse yeni hamle yapmak istemektedir.
                    {
                        hamleOynama = 0;
                        while(hamleOynama == 0)
                        {
                            printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                            scanf("%d%d", &tasSatir, &tasSutun);
                            printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                            scanf("%d%d", &hamleSatir, &hamleSutun);
                            tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                            tasSutun += 1;
                            hamleSatir += 1;
                            hamleSutun += 1;
                            hamleOynama = 0;
                            oyunTahtasiKopyala(boyut, sonOyunTahtasi, ilkOyunTahtasi); // ilkOyunTahtasi dizisindeki değerleri sonOyunTahtasi dizisine kopyalarız.
                            if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                            {
                                if ((sira%2) == 0) // sira değişkeninin 2 ile bölümünden kalan 0 ise ilk oyuncunun sırasıdır, hamle ilk oyuncunundur.
                                {
                                    oyuncuBilgisiKopyala(&Oyuncu1, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                    sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                                }
                                else // Değilse sıra ikinci oyuncunundur, hamle ikinci oyuncunundur.
                                {
                                    oyuncuBilgisiKopyala(&Oyuncu2, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                    sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu2);
                                }
                                hamleOynama = 1;
                            }  
                            else
                            {
                                printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                            }
                        }
                        undoRedo = 0; // Menüden çıkmak için 0 yaparız.
                    }
                    else if (undoRedo == 2) // Kullanıcı 2 değerini girdiyse eski hamlesini istemektedir.
                    {
                        undoRedo = 0; // Ek işleme gerek yoktur. sonOyunTahtasi matrisinde eski hamle vardır. 0 yapıp çıkarız.
                    }
                    else if (undoRedo == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
                    {
                        FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                        kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                        fputs("P\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                        fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                        fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                        fputs("R\n", kaydet); // oyuncunun Redo menüsünde olduğunu gösteren char kaydetme
                        for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                        {
                            for (j = 0; j < (boyut+4); j++)
                            {
                                fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                            }
                            fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                        }
                        for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                        {
                            for (j = 0; j < (boyut+4); j++)
                            {
                                fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                            }
                            fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                        }
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu2.puan, Oyuncu2.fazlaTas, Oyuncu2.tasA.tasSayisi, Oyuncu2.tasB.tasSayisi, Oyuncu2.tasC.tasSayisi, Oyuncu2.tasD.tasSayisi, Oyuncu2.tasE.tasSayisi, Oyuncu2.isim); // Oyuncu2'in bilgilerini kaydetme
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                        fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                        exit(-1); // Program sonlandırılır.
                    }
                }
                menu = 0;
            }
            else if (menu == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
            {
                FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                fputs("P\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                fputs("U\n", kaydet); // oyuncunun Undo menüsünde olduğunu gösteren char kaydetme
                for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu2.puan, Oyuncu2.fazlaTas, Oyuncu2.tasA.tasSayisi, Oyuncu2.tasB.tasSayisi, Oyuncu2.tasC.tasSayisi, Oyuncu2.tasD.tasSayisi, Oyuncu2.tasE.tasSayisi, Oyuncu2.isim); // Oyuncu2'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                exit(-1); // Program sonlandırılır.
            }
            else // 1,2 ve 3 dışında değer girildiyse kullanıcı hatalı değer girmiştir.
            {
                menu = 5;
                printf("\nLütfen geçerli bir menü değeri giriniz.\n");
            }
        }
        sira += 1; // Turun sonraki oyuncuya geçmesi için sira değişkeni 1 artar.
    }
    printf(RED "\nOYUN BİTMİŞTİR!\n" RESET);
    skorTablosuYazdir(Oyuncu1, Oyuncu2);
}

void oyuncuVsComputer(int boyut, char *oyuncu1) // Bilgisayara karşı oynama modu için fonksiyon
{
    oyuncu Oyuncu1, bilgisayarOyuncu, geciciOyuncu; // Oyun sırasında oyuncuların verilerini tutacak oyuncu türündeki değişkenlerin tanımı
    int sira = 0; // Oyuncuların sırayla oyunu oynaması için sira değişkeni, değerin 2 ile bölümünde kalan 0 ise ilk oyuncu, değil ise bilgisayarın sırasıdır.
    int i, j; // for ve while döngülerinde kullanmak için oluşturulan değişken(ler)
    int tasSatir, tasSutun, hamleSatir, hamleSutun; // Oyuncuların hamle yapmak için girecekleri koordinat bilgilerini tutacak değişkenler
    int menu; // Oyun içinde hamle yapma, undo/redo, kaydedip çıkma gibi işlemler için kullanılacak menünün while döngüsünde kullanılacak değişkeni
    int hamleOynama; // Kullanıcı geçersiz bir hamle girerse tekrar değer almak için oluşturulan while döngüsünden çıkmak için kullanılacak değişken
    int undoRedo; // Undo Redo işlemlerindeki menüde kullanılacak değişkenin tanımı
    char **ilkOyunTahtasi; // Oyun tahtasının ilk hâlini tutmak için kullanılacak char dizisi
    char **sonOyunTahtasi; // Oyun tahtasının son hâlini tutmak için kullanılacak char dizisi
    Oyuncu1.fazlaTas = 0; // oyuncu türündeki değişkenlerin içindeki verilere başlangıç değerleri verme
    Oyuncu1.puan = 0;
    Oyuncu1.tasA.tasRengi ='A';
    Oyuncu1.tasA.tasSayisi = 0;
    Oyuncu1.tasB.tasRengi ='B';
    Oyuncu1.tasB.tasSayisi = 0;
    Oyuncu1.tasC.tasRengi ='C';
    Oyuncu1.tasC.tasSayisi = 0;
    Oyuncu1.tasD.tasRengi ='D';
    Oyuncu1.tasD.tasSayisi = 0;
    Oyuncu1.tasE.tasRengi ='E';
    Oyuncu1.tasE.tasSayisi = 0;
    strcpy(Oyuncu1.isim, oyuncu1);
    bilgisayarOyuncu.fazlaTas = 0;
    bilgisayarOyuncu.puan = 0;
    bilgisayarOyuncu.tasA.tasRengi ='A';
    bilgisayarOyuncu.tasA.tasSayisi = 0;
    bilgisayarOyuncu.tasB.tasRengi ='B';
    bilgisayarOyuncu.tasB.tasSayisi = 0;
    bilgisayarOyuncu.tasC.tasRengi ='C';
    bilgisayarOyuncu.tasC.tasSayisi = 0;
    bilgisayarOyuncu.tasD.tasRengi ='D';
    bilgisayarOyuncu.tasD.tasSayisi = 0;
    bilgisayarOyuncu.tasE.tasRengi ='E';
    bilgisayarOyuncu.tasE.tasSayisi = 0;
    strcpy(bilgisayarOyuncu.isim, "PC");
    geciciOyuncu.fazlaTas = 0;
    geciciOyuncu.puan = 0;
    geciciOyuncu.tasA.tasRengi ='A';
    geciciOyuncu.tasA.tasSayisi = 0;
    geciciOyuncu.tasB.tasRengi ='B';
    geciciOyuncu.tasB.tasSayisi = 0;
    geciciOyuncu.tasC.tasRengi ='C';
    geciciOyuncu.tasC.tasSayisi = 0;
    geciciOyuncu.tasD.tasRengi ='D';
    geciciOyuncu.tasD.tasSayisi = 0;
    geciciOyuncu.tasE.tasRengi ='E';
    geciciOyuncu.tasE.tasSayisi = 0;
    strcpy(geciciOyuncu.isim, "eskiVeri");
    sonOyunTahtasi = oyunTahtasiOlustur(boyut); // Oynayacağımız oyun tahtası oluşturup sonOyunTahtasi char dizisine atıyoruz.
    ilkOyunTahtasi = (char**)calloc((boyut+4), sizeof(char*)); // Oyun tahtasının ilk hâlini tutmak için kullanılacak ilkOyunTahtasi char dizisinin tanımı
    for (i = 0; i < (boyut+4); i++)
    {
        ilkOyunTahtasi[i] = (char*)calloc((boyut+4), sizeof(char));
    }
    while (oyunBittiMi(boyut, sonOyunTahtasi) == 0)
    {
        if ((sira%2) == 0) // sira değişkeninin 2 ile bölümünde kalan 0 ise ilk oyuncunun sırasıdır.
        {
            printf("\n%s oyuncusunun sırası!\n", Oyuncu1.isim);
            oyuncuBilgisiKopyala(&geciciOyuncu, Oyuncu1); // Oyuncu1'nin bilgilerini kaydetme, undo işleminde kullanılacak
        }
        else // Değilse ise bilgisayarın sırasıdır.
        {
            printf("\n%s oyuncusunun sırası!\n", bilgisayarOyuncu.isim);
        }
        printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
        oyunTahtasiKopyala(boyut, ilkOyunTahtasi, sonOyunTahtasi); // Oyun tahtasının ilk hâlini tutmak için ilkOyunTahtasi değişkenine sonOyunTahtasi değişkeni bilgilerini atıyoruz. Undo, Redo işlemlerinde kullanılacak. 
        oyunTahtasiYazdir(boyut, sonOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
        if ((sira%2)==0) // Bilgisayar olmayan oyuncunun sırasıysa menü açılır.
        {
            menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
            while (menu != 0) // Oyuncunun hamle yapmak ve kaydedip çıkmak arasında seçim yapmasına olanak veren menü
            {
                printf("\nYapmak istediğiniz işlemi seçiniz.\n1. Hamle Yap\n2. Kaydet ve Çık\nİşleminiz:"); // Kullanıcıdan yapmak istediği işlem için değer alma
                scanf("%d", &menu);
                if (menu == 1) // Kullanıcı 1 değerini girerse hamle yapmak istemektedir.
                {
                    hamleOynama = 0;
                    while(hamleOynama == 0)
                    {
                        printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                        scanf("%d%d", &tasSatir, &tasSutun);
                        printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                        scanf("%d%d", &hamleSatir, &hamleSutun);
                        tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                        tasSutun += 1;
                        hamleSatir += 1;
                        hamleSutun += 1;
                        hamleOynama = 0;
                        if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                        {
                            sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                            hamleOynama = 1;
                        }  
                        else
                        {
                            printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                        }
                    }
                    menu = 0;
                }
                else if (menu == 2) // Kullanıcı 2 değerini girerse kaydedip çıkmak istemektedir.
                {
                    FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                    kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                    fputs("C\n", kaydet); // oyuncuVsComputer modunda olduğuna dair bir char kaydetme
                    fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                    fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                    fputs("F\n", kaydet); // oyuncunun ilk hamle hakkında olduğunu gösteren char kaydetme
                    for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                    {
                        for (j = 0; j < (boyut+4); j++)
                        {
                            fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                        }
                        fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                    }
                    for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                    {
                        for (j = 0; j < (boyut+4); j++)
                        {
                            fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                        }
                        fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                    }
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", bilgisayarOyuncu.puan, bilgisayarOyuncu.fazlaTas, bilgisayarOyuncu.tasA.tasSayisi, bilgisayarOyuncu.tasB.tasSayisi, bilgisayarOyuncu.tasC.tasSayisi, bilgisayarOyuncu.tasD.tasSayisi, bilgisayarOyuncu.tasE.tasSayisi, bilgisayarOyuncu.isim); // Oyuncu2'in bilgilerini kaydetme
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                    fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                    exit(-1); // Program sonlandırılır.
                }
                else // Kullanıcı 1 veya 2 dışında değer girdiyse yanlış değer girmiştir.
                {
                    printf("\nLütfen menü için geçerli bir değer giriniz.\n");
                    menu = 5;
                }
            }
            printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
            printf("\nOyun Tahtasının İlk Hâli:\n"); // Oyun Tahtasının ilk ve son hâllerini yazdırma
            oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
            printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
            printf("\nOyun Tahtasının Son Hâli:\n");
            oyunTahtasiYazdir(boyut, sonOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
            menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
            while (menu != 0)
            {
                printf("\nYapmak istediğiniz işlemi seçiniz.\n1. Turu Bitir\n2. Hamleyi Geri Al\n3. Kaydet ve Çık\nİşleminiz:"); // Kullanıcıdan yapmak istediği işlem için değer alma
                scanf("%d", &menu);
                if (menu == 1) // Kullanıcı 1 değerini girerse sonraki oyuncu geçilir.
                {
                    menu = 0;
                    printf("\nSonraki oyuncuya geçiliyor...\n");
                }
                else if (menu == 2) // Kullanıcı 2 değerini girerse hamleyi geri alma işlemine geçilir.
                {
                    printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
                    printf("\nOyun Tahtasının İlk Hâli:\n");
                    oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
                    undoRedo = 5;
                    while (undoRedo != 0)
                    {
                        printf("\nYapmak istediğiniz işlemi seçiniz.\n1.Yeni Hamle Yap\n2.Eski Hamleyi Yap.\n3.Kaydet ve Çık\nİşleminiz:");
                        scanf("%d", &undoRedo);
                        if (undoRedo == 1) // Kullanıcı 1 değerini girdiyse yeni hamle yapmak istemektedir.
                        {
                            hamleOynama = 0;
                            while(hamleOynama == 0)
                            {
                                printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                                scanf("%d%d", &tasSatir, &tasSutun);
                                printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                                scanf("%d%d", &hamleSatir, &hamleSutun);
                                tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                                tasSutun += 1;
                                hamleSatir += 1;
                                hamleSutun += 1;
                                hamleOynama = 0;
                                oyunTahtasiKopyala(boyut, sonOyunTahtasi, ilkOyunTahtasi); // ilkOyunTahtasi dizisindeki değerleri sonOyunTahtasi dizisine kopyalarız.
                                if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                                {
                                    oyuncuBilgisiKopyala(&Oyuncu1, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                    sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                                    hamleOynama = 1;
                                }  
                                else
                                {
                                    printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                                }
                            }
                            undoRedo = 0; // Menüden çıkmak için 0 yaparız.
                        }
                        else if (undoRedo == 2) // Kullanıcı 2 değerini girdiyse eski hamlesini istemektedir.
                        {
                            undoRedo = 0; // Ek işleme gerek yoktur. sonOyunTahtasi matrisinde eski hamle vardır. 0 yapıp çıkarız.
                        }
                        else if (undoRedo == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
                        {
                            FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                            kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                            fputs("C\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                            fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                            fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                            fputs("R\n", kaydet); // oyuncunun Redo menüsünde olduğunu gösteren char kaydetme
                            for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                            {
                                for (j = 0; j < (boyut+4); j++)
                                {
                                    fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                                }
                                fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                            }
                            for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                            {
                                for (j = 0; j < (boyut+4); j++)
                                {
                                    fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                                }
                                fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                            }
                            fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                            fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", bilgisayarOyuncu.puan, bilgisayarOyuncu.fazlaTas, bilgisayarOyuncu.tasA.tasSayisi, bilgisayarOyuncu.tasB.tasSayisi, bilgisayarOyuncu.tasC.tasSayisi, bilgisayarOyuncu.tasD.tasSayisi, bilgisayarOyuncu.tasE.tasSayisi, bilgisayarOyuncu.isim); // Oyuncu2'in bilgilerini kaydetme
                            fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                            fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                            exit(-1); // Program sonlandırılır.
                        }
                    }
                    menu = 0;
                }
                else if (menu == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
                {
                    FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                    kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                    fputs("C\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                    fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                    fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                    fputs("U\n", kaydet); // oyuncunun Undo menüsünde olduğunu gösteren char kaydetme
                    for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                    {
                        for (j = 0; j < (boyut+4); j++)
                        {
                            fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                        }
                        fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                    }
                    for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                    {
                        for (j = 0; j < (boyut+4); j++)
                        {
                            fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                        }
                        fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                    }
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", bilgisayarOyuncu.puan, bilgisayarOyuncu.fazlaTas, bilgisayarOyuncu.tasA.tasSayisi, bilgisayarOyuncu.tasB.tasSayisi, bilgisayarOyuncu.tasC.tasSayisi, bilgisayarOyuncu.tasD.tasSayisi, bilgisayarOyuncu.tasE.tasSayisi, bilgisayarOyuncu.isim); // Oyuncu2'in bilgilerini kaydetme
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                    fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                    exit(-1); // Program sonlandırılır.
                }
                else // 1,2 ve 3 dışında değer girildiyse kullanıcı hatalı değer girmiştir.
                {
                    menu = 5;
                    printf("\nLütfen geçerli bir menü değeri giriniz.\n");
                }
            }
            sira += 1; // Turun sonraki oyuncuya geçmesi için sira değişkeni 1 artar.
        }
        else // sira değişkenin 2'ye bölümünden kalan 1 ise sıra bilgisayardadır.
        {
            bilgisayarMod(boyut, sonOyunTahtasi, &bilgisayarOyuncu, Oyuncu1);
            sira += 1; // Turun sonraki oyuncuya geçmesi için sira değişkeni 1 artar.
        }
    }
    printf(RED "\nOYUN BİTMİŞTİR!\n" RESET);
    skorTablosuYazdir(Oyuncu1, bilgisayarOyuncu);
}

void oyuncuVsComputerDevam() // Kaydedilmiş oyuncuVsComputer moduna devam için fonksiyon
{
    oyuncu Oyuncu1, bilgisayarOyuncu, geciciOyuncu; // Oyun sırasında oyuncuların verilerini tutacak oyuncu türündeki değişkenlerin tanımı
    int sira = 0; // Oyuncuların sırayla oyunu oynaması için sira değişkeni, değerin 2 ile bölümünde kalan 0 ise ilk oyuncu, değil ise bilgisayarın sırasıdır.
    int i, j; // for ve while döngülerinde kullanmak için oluşturulan değişken(ler)
    int tasSatir, tasSutun, hamleSatir, hamleSutun; // Oyuncuların hamle yapmak için girecekleri koordinat bilgilerini tutacak değişkenler
    int menu; // Oyun içinde hamle yapma, undo/redo, kaydedip çıkma gibi işlemler için kullanılacak menünün while döngüsünde kullanılacak değişkeni
    int hamleOynama; // Kullanıcı geçersiz bir hamle girerse tekrar değer almak için oluşturulan while döngüsünden çıkmak için kullanılacak değişken
    int undoRedo; // Undo Redo işlemlerindeki menüde kullanılacak değişkenin tanımı
    int boyut; // Boyut bilgisini almak için değişken
    char **ilkOyunTahtasi; // Oyun tahtasının ilk hâlini tutmak için kullanılacak char dizisi
    char **sonOyunTahtasi; // Oyun tahtasının son hâlini tutmak için kullanılacak char dizisi
    char hangiMenu; // Oyuncunun ilk hamlede mi, undo redo işlemlerindeki menülerden hangisinde olduğunu tutan değişken;
    FILE *oku; // skippity.txt dosyasını okumak için oluşturulan değişken
    int satir = 1; // Dosya okumada kaçıncı satırda olduğumuzu gösteren değişken
    char karakter; // Dosyadaki karakterleri okumak için değişken
    oku = fopen("skippity.txt", "r"); // oku değişkeninde skippity.txt dosyasınını okuma modunda açıyoruz.
    while (fscanf(oku, "%c", &karakter) != EOF) // Dosyanın sonuna gelene kadar okuma yapmak için while döngüsü
    {
        if (satir == 1) // İlk satırda bulunuyorsak ikinci ve üçüncü satırdaki boyut ve sira değişkenlerini okuyabilirim.
        {
            fscanf(oku, "%d\n", &boyut); // boyut değişkeni için değer atama;
            fscanf(oku, "%d\n", &sira); // sira değişkeni için değer atama;
            satir += 3; // İki satır okuduğumuz ve ilk satırı atladığımız için satir değişkeni 3 artar.
        }
        if (satir == 4) // 4. satırda oyuncunun hangi menüde olduğu bilgisi tutulur.
        {
            fscanf(oku, "%c\n", &hangiMenu); // hangiMenu değişkeni için değer atama
            satir += 1; // Bir satır okuduğumuz için satir değişkeni 1 artar.
        }
        if (satir == 5) // 5. satırdan ilkOyunTahtasi ve sonOyunTahtasi char dizisi bilgisi tutulur.
        {
            ilkOyunTahtasi = (char**)calloc((boyut+4), sizeof(char*)); // ilkOyunTahtasi char dizisinin boyut bilgisinin tanımlanması
            for (i = 0; i < (boyut+4); i++)
            {
                ilkOyunTahtasi[i] = (char*)calloc((boyut+4), sizeof(char));
            }
            sonOyunTahtasi = (char**)calloc((boyut+4), sizeof(char*)); // sonOyunTahtasi char dizisinin boyut bilgsinin tanımlanması
            for (i = 0; i < (boyut+4); i++)
            {
                sonOyunTahtasi[i] = (char*)calloc((boyut+4), sizeof(char));
            }
            for (i = 0; i < (boyut+4); i++) // İç içe iki for döngüsünde ilkOyunTahtasi char dizileri için değişkenler alma
            {
                for (j = 0; j < (boyut+4); j++)
                {
                    if (j != (boyut+3)) // Satırın son elemanına gelmediysek \n karakteri olmadan karakter okuruz.
                    {
                        fscanf(oku, "%c", &ilkOyunTahtasi[i][j]);
                    }
                    else // Satırın son elemanına geldiysek \n karakteri ile karakteri okuyup sonraki satıra geçeriz.
                    {
                        fscanf(oku, "%c\n", &ilkOyunTahtasi[i][j]);
                    }
                }
            }
            for (i = 0; i < (boyut+4); i++) // İç içe iki for döngüsünde sonOyunTahtasi char dizileri için değişkenler alma
            {
                for (j = 0; j < (boyut+4); j++)
                {
                    if (j != (boyut+3)) // Satırın son elemanına gelmediysek \n karakteri olmadan karakter okuruz.
                    {
                        fscanf(oku, "%c", &sonOyunTahtasi[i][j]);
                    }
                    else // Satırın son elemanına geldiysek \n karakteri ile karakteri okuyup sonraki satıra geçeriz.
                    {
                        fscanf(oku, "%c\n", &sonOyunTahtasi[i][j]);
                    }
                }
            }
            satir += (2*(boyut+4)); // İki tane (boyut+4) boyutunda kare matris okuğumuz için satır sayısı 2*(boyut+4) kadar artmıştır.
        }
        if (satir == (5+(2*(boyut+4)))) // Oyun tahtalarını da okuduktan sonra geriye oyuncu türündeki değişkenlerin verileri kalmıştır.
        {
            fscanf(oku, "%d\n", &Oyuncu1.puan); // Oyuncu1 için her satırdaki veriyi tek tek okuruz.
            fscanf(oku, "%d\n", &Oyuncu1.fazlaTas);
            fscanf(oku, "%d\n", &Oyuncu1.tasA.tasSayisi);
            fscanf(oku, "%d\n", &Oyuncu1.tasB.tasSayisi);
            fscanf(oku, "%d\n", &Oyuncu1.tasC.tasSayisi);
            fscanf(oku, "%d\n", &Oyuncu1.tasD.tasSayisi);
            fscanf(oku, "%d\n", &Oyuncu1.tasE.tasSayisi);
            fscanf(oku, "%s\n", Oyuncu1.isim);
            fscanf(oku, "%d\n", &bilgisayarOyuncu.puan); // bilgisayarOyuncu için her satırdaki veriyi tek tek okuruz.
            fscanf(oku, "%d\n", &bilgisayarOyuncu.fazlaTas);
            fscanf(oku, "%d\n", &bilgisayarOyuncu.tasA.tasSayisi);
            fscanf(oku, "%d\n", &bilgisayarOyuncu.tasB.tasSayisi);
            fscanf(oku, "%d\n", &bilgisayarOyuncu.tasC.tasSayisi);
            fscanf(oku, "%d\n", &bilgisayarOyuncu.tasD.tasSayisi);
            fscanf(oku, "%d\n", &bilgisayarOyuncu.tasE.tasSayisi);
            fscanf(oku, "%s\n", bilgisayarOyuncu.isim);
            fscanf(oku, "%d\n", &geciciOyuncu.puan); // eskiVeri için her satırdaki veriyi tek tek okuruz.
            fscanf(oku, "%d\n", &geciciOyuncu.fazlaTas);
            fscanf(oku, "%d\n", &geciciOyuncu.tasA.tasSayisi);
            fscanf(oku, "%d\n", &geciciOyuncu.tasB.tasSayisi);
            fscanf(oku, "%d\n", &geciciOyuncu.tasC.tasSayisi);
            fscanf(oku, "%d\n", &geciciOyuncu.tasD.tasSayisi);
            fscanf(oku, "%d\n", &geciciOyuncu.tasE.tasSayisi);
            fscanf(oku, "%s\n", geciciOyuncu.isim);
            satir += 1; // Değerleri aldıktan sonra bir daha bu veri alma işlemini yapmamak için satir değişkeni 1 artırma
        }
    }
    fclose(oku); // oku değişkeninde skippity.txt dosyasını açıp okuduktan sonra kapatma
    if (hangiMenu == 'F')
    {
        if ((sira%2) == 0) // sira değişkeninin 2 ile bölümünde kalan 0 ise ilk oyuncunun sırasıdır.
        {
            printf("\n%s oyuncusunun sırası!\n", Oyuncu1.isim);
            oyuncuBilgisiKopyala(&geciciOyuncu, Oyuncu1); // Oyuncu1'nin bilgilerini kaydetme, undo işleminde kullanılacak
        }
        else // Değilse ise bilgisayarın sırasıdır.
        {
            printf("\n%s oyuncusunun sırası!\n", bilgisayarOyuncu.isim);
        }
        printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
        oyunTahtasiKopyala(boyut, ilkOyunTahtasi, sonOyunTahtasi); // Oyun tahtasının ilk hâlini tutmak için ilkOyunTahtasi değişkenine sonOyunTahtasi değişkeni bilgilerini atıyoruz. Undo, Redo işlemlerinde kullanılacak. 
        oyunTahtasiYazdir(boyut, sonOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
        if ((sira%2)==0) // Bilgisayar olmayan oyuncunun sırasıysa menü açılır.
        {
            menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
            while (menu != 0) // Oyuncunun hamle yapmak ve kaydedip çıkmak arasında seçim yapmasına olanak veren menü
            {
                printf("\nYapmak istediğiniz işlemi seçiniz.\n1. Hamle Yap\n2. Kaydet ve Çık\nİşleminiz:"); // Kullanıcıdan yapmak istediği işlem için değer alma
                scanf("%d", &menu);
                if (menu == 1) // Kullanıcı 1 değerini girerse hamle yapmak istemektedir.
                {
                    hamleOynama = 0;
                    while(hamleOynama == 0)
                    {
                        printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                        scanf("%d%d", &tasSatir, &tasSutun);
                        printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                        scanf("%d%d", &hamleSatir, &hamleSutun);
                        tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                        tasSutun += 1;
                        hamleSatir += 1;
                        hamleSutun += 1;
                        hamleOynama = 0;
                        if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                        {
                            sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                            hamleOynama = 1;
                        }  
                        else
                        {
                            printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                        }
                    }
                    menu = 0;
                }
                else if (menu == 2) // Kullanıcı 2 değerini girerse kaydedip çıkmak istemektedir.
                {
                    FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                    kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                    fputs("C\n", kaydet); // oyuncuVsComputer modunda olduğuna dair bir char kaydetme
                    fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                    fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                    fputs("F\n", kaydet); // oyuncunun ilk hamle hakkında olduğunu gösteren char kaydetme
                    for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                    {
                        for (j = 0; j < (boyut+4); j++)
                        {
                            fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                        }
                        fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                    }
                    for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                    {
                        for (j = 0; j < (boyut+4); j++)
                        {
                            fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                        }
                        fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                    }
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", bilgisayarOyuncu.puan, bilgisayarOyuncu.fazlaTas, bilgisayarOyuncu.tasA.tasSayisi, bilgisayarOyuncu.tasB.tasSayisi, bilgisayarOyuncu.tasC.tasSayisi, bilgisayarOyuncu.tasD.tasSayisi, bilgisayarOyuncu.tasE.tasSayisi, bilgisayarOyuncu.isim); // Oyuncu2'in bilgilerini kaydetme
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                    fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                    exit(-1); // Program sonlandırılır.
                }
                else // Kullanıcı 1 veya 2 dışında değer girdiyse yanlış değer girmiştir.
                {
                    printf("\nLütfen menü için geçerli bir değer giriniz.\n");
                    menu = 5;
                }
            }
            printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
            printf("\nOyun Tahtasının İlk Hâli:\n"); // Oyun Tahtasının ilk ve son hâllerini yazdırma
            oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
            printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
            printf("\nOyun Tahtasının Son Hâli:\n");
            oyunTahtasiYazdir(boyut, sonOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
            menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
            while (menu != 0)
            {
                printf("\nYapmak istediğiniz işlemi seçiniz.\n1. Turu Bitir\n2. Hamleyi Geri Al\n3. Kaydet ve Çık\nİşleminiz:"); // Kullanıcıdan yapmak istediği işlem için değer alma
                scanf("%d", &menu);
                if (menu == 1) // Kullanıcı 1 değerini girerse sonraki oyuncu geçilir.
                {
                    menu = 0;
                    printf("\nSonraki oyuncuya geçiliyor...\n");
                }
                else if (menu == 2) // Kullanıcı 2 değerini girerse hamleyi geri alma işlemine geçilir.
                {
                    printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
                    printf("\nOyun Tahtasının İlk Hâli:\n");
                    oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
                    undoRedo = 5;
                    while (undoRedo != 0)
                    {
                        printf("\nYapmak istediğiniz işlemi seçiniz.\n1.Yeni Hamle Yap\n2.Eski Hamleyi Yap.\n3.Kaydet ve Çık\nİşleminiz:");
                        scanf("%d", &undoRedo);
                        if (undoRedo == 1) // Kullanıcı 1 değerini girdiyse yeni hamle yapmak istemektedir.
                        {
                            hamleOynama = 0;
                            while(hamleOynama == 0)
                            {
                                printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                                scanf("%d%d", &tasSatir, &tasSutun);
                                printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                                scanf("%d%d", &hamleSatir, &hamleSutun);
                                tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                                tasSutun += 1;
                                hamleSatir += 1;
                                hamleSutun += 1;
                                hamleOynama = 0;
                                oyunTahtasiKopyala(boyut, sonOyunTahtasi, ilkOyunTahtasi); // ilkOyunTahtasi dizisindeki değerleri sonOyunTahtasi dizisine kopyalarız.
                                if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                                {
                                    oyuncuBilgisiKopyala(&Oyuncu1, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                    sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                                    hamleOynama = 1;
                                }  
                                else
                                {
                                    printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                                }
                            }
                            undoRedo = 0; // Menüden çıkmak için 0 yaparız.
                        }
                        else if (undoRedo == 2) // Kullanıcı 2 değerini girdiyse eski hamlesini istemektedir.
                        {
                            undoRedo = 0; // Ek işleme gerek yoktur. sonOyunTahtasi matrisinde eski hamle vardır. 0 yapıp çıkarız.
                        }
                        else if (undoRedo == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
                        {
                            FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                            kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                            fputs("C\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                            fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                            fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                            fputs("R\n", kaydet); // oyuncunun Redo menüsünde olduğunu gösteren char kaydetme
                            for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                            {
                                for (j = 0; j < (boyut+4); j++)
                                {
                                    fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                                }
                                fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                            }
                            for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                            {
                                for (j = 0; j < (boyut+4); j++)
                                {
                                    fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                                }
                                fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                            }
                            fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                            fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", bilgisayarOyuncu.puan, bilgisayarOyuncu.fazlaTas, bilgisayarOyuncu.tasA.tasSayisi, bilgisayarOyuncu.tasB.tasSayisi, bilgisayarOyuncu.tasC.tasSayisi, bilgisayarOyuncu.tasD.tasSayisi, bilgisayarOyuncu.tasE.tasSayisi, bilgisayarOyuncu.isim); // Oyuncu2'in bilgilerini kaydetme
                            fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                            fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                            exit(-1); // Program sonlandırılır.
                        }
                    }
                    menu = 0;
                }
                else if (menu == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
                {
                    FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                    kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                    fputs("C\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                    fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                    fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                    fputs("U\n", kaydet); // oyuncunun Undo menüsünde olduğunu gösteren char kaydetme
                    for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                    {
                        for (j = 0; j < (boyut+4); j++)
                        {
                            fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                        }
                        fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                    }
                    for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                    {
                        for (j = 0; j < (boyut+4); j++)
                        {
                            fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                        }
                        fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                    }
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", bilgisayarOyuncu.puan, bilgisayarOyuncu.fazlaTas, bilgisayarOyuncu.tasA.tasSayisi, bilgisayarOyuncu.tasB.tasSayisi, bilgisayarOyuncu.tasC.tasSayisi, bilgisayarOyuncu.tasD.tasSayisi, bilgisayarOyuncu.tasE.tasSayisi, bilgisayarOyuncu.isim); // Oyuncu2'in bilgilerini kaydetme
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                    fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                    exit(-1); // Program sonlandırılır.
                }
                else // 1,2 ve 3 dışında değer girildiyse kullanıcı hatalı değer girmiştir.
                {
                    menu = 5;
                    printf("\nLütfen geçerli bir menü değeri giriniz.\n");
                }
            }
            sira += 1; // Turun sonraki oyuncuya geçmesi için sira değişkeni 1 artar.
        }
    }
    else if (hangiMenu == 'U')
    {
        printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
        printf("\nOyun Tahtasının İlk Hâli:\n"); // Oyun Tahtasının ilk ve son hâllerini yazdırma
        oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
        printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
        printf("\nOyun Tahtasının Son Hâli:\n");
        oyunTahtasiYazdir(boyut, sonOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
        menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
        while (menu != 0)
        {
            printf("\nYapmak istediğiniz işlemi seçiniz.\n1. Turu Bitir\n2. Hamleyi Geri Al\n3. Kaydet ve Çık\nİşleminiz:"); // Kullanıcıdan yapmak istediği işlem için değer alma
            scanf("%d", &menu);
            if (menu == 1) // Kullanıcı 1 değerini girerse sonraki oyuncu geçilir.
            {
                menu = 0;
                printf("\nSonraki oyuncuya geçiliyor...\n");
            }
            else if (menu == 2) // Kullanıcı 2 değerini girerse hamleyi geri alma işlemine geçilir.
            {
                printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
                printf("\nOyun Tahtasının İlk Hâli:\n");
                oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
                undoRedo = 5;
                while (undoRedo != 0)
                {
                    printf("\nYapmak istediğiniz işlemi seçiniz.\n1.Yeni Hamle Yap\n2.Eski Hamleyi Yap.\n3.Kaydet ve Çık\nİşleminiz:");
                    scanf("%d", &undoRedo);
                    if (undoRedo == 1) // Kullanıcı 1 değerini girdiyse yeni hamle yapmak istemektedir.
                    {
                        hamleOynama = 0;
                        while(hamleOynama == 0)
                        {
                            printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                            scanf("%d%d", &tasSatir, &tasSutun);
                            printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                            scanf("%d%d", &hamleSatir, &hamleSutun);
                            tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                            tasSutun += 1;
                            hamleSatir += 1;
                            hamleSutun += 1;
                            hamleOynama = 0;
                            oyunTahtasiKopyala(boyut, sonOyunTahtasi, ilkOyunTahtasi); // ilkOyunTahtasi dizisindeki değerleri sonOyunTahtasi dizisine kopyalarız.
                            if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                            {
                                oyuncuBilgisiKopyala(&Oyuncu1, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                                hamleOynama = 1;
                            }  
                            else
                            {
                                printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                            }
                        }
                        undoRedo = 0; // Menüden çıkmak için 0 yaparız.
                    }
                    else if (undoRedo == 2) // Kullanıcı 2 değerini girdiyse eski hamlesini istemektedir.
                    {
                        undoRedo = 0; // Ek işleme gerek yoktur. sonOyunTahtasi matrisinde eski hamle vardır. 0 yapıp çıkarız.
                    }
                    else if (undoRedo == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
                    {
                        FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                        kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                        fputs("C\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                        fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                        fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                        fputs("R\n", kaydet); // oyuncunun Redo menüsünde olduğunu gösteren char kaydetme
                        for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                        {
                            for (j = 0; j < (boyut+4); j++)
                            {
                                fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                            }
                            fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                        }
                        for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                        {
                            for (j = 0; j < (boyut+4); j++)
                            {
                                fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                            }
                            fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                        }
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", bilgisayarOyuncu.puan, bilgisayarOyuncu.fazlaTas, bilgisayarOyuncu.tasA.tasSayisi, bilgisayarOyuncu.tasB.tasSayisi, bilgisayarOyuncu.tasC.tasSayisi, bilgisayarOyuncu.tasD.tasSayisi, bilgisayarOyuncu.tasE.tasSayisi, bilgisayarOyuncu.isim); // Oyuncu2'in bilgilerini kaydetme
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                        fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                        exit(-1); // Program sonlandırılır.
                    }
                }
                menu = 0;
            }
            else if (menu == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
            {
                FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                fputs("C\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                fputs("U\n", kaydet); // oyuncunun Undo menüsünde olduğunu gösteren char kaydetme
                for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", bilgisayarOyuncu.puan, bilgisayarOyuncu.fazlaTas, bilgisayarOyuncu.tasA.tasSayisi, bilgisayarOyuncu.tasB.tasSayisi, bilgisayarOyuncu.tasC.tasSayisi, bilgisayarOyuncu.tasD.tasSayisi, bilgisayarOyuncu.tasE.tasSayisi, bilgisayarOyuncu.isim); // Oyuncu2'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                exit(-1); // Program sonlandırılır.
            }
            else // 1,2 ve 3 dışında değer girildiyse kullanıcı hatalı değer girmiştir.
            {
                menu = 5;
                printf("\nLütfen geçerli bir menü değeri giriniz.\n");
            }
        }
        sira += 1; // Turun sonraki oyuncuya geçmesi için sira değişkeni 1 artar.
    }
    else if (hangiMenu == 'R')
    {
        menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
        while (menu != 0)
        {
            menu = 2;
            if (menu == 1) // Kullanıcı 1 değerini girerse sonraki oyuncu geçilir.
            {
                menu = 0;
                printf("\nSonraki oyuncuya geçiliyor...\n");
            }
            else if (menu == 2) // Kullanıcı 2 değerini girerse hamleyi geri alma işlemine geçilir.
            {
                printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
                printf("\nOyun Tahtasının İlk Hâli:\n");
                oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
                undoRedo = 5;
                while (undoRedo != 0)
                {
                    printf("\nYapmak istediğiniz işlemi seçiniz.\n1.Yeni Hamle Yap\n2.Eski Hamleyi Yap.\n3.Kaydet ve Çık\nİşleminiz:");
                    scanf("%d", &undoRedo);
                    if (undoRedo == 1) // Kullanıcı 1 değerini girdiyse yeni hamle yapmak istemektedir.
                    {
                        hamleOynama = 0;
                        while(hamleOynama == 0)
                        {
                            printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                            scanf("%d%d", &tasSatir, &tasSutun);
                            printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                            scanf("%d%d", &hamleSatir, &hamleSutun);
                            tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                            tasSutun += 1;
                            hamleSatir += 1;
                            hamleSutun += 1;
                            hamleOynama = 0;
                            oyunTahtasiKopyala(boyut, sonOyunTahtasi, ilkOyunTahtasi); // ilkOyunTahtasi dizisindeki değerleri sonOyunTahtasi dizisine kopyalarız.
                            if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                            {
                                oyuncuBilgisiKopyala(&Oyuncu1, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                                hamleOynama = 1;
                            }  
                            else
                            {
                                printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                            }
                        }
                        undoRedo = 0; // Menüden çıkmak için 0 yaparız.
                    }
                    else if (undoRedo == 2) // Kullanıcı 2 değerini girdiyse eski hamlesini istemektedir.
                    {
                        undoRedo = 0; // Ek işleme gerek yoktur. sonOyunTahtasi matrisinde eski hamle vardır. 0 yapıp çıkarız.
                    }
                    else if (undoRedo == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
                    {
                        FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                        kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                        fputs("C\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                        fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                        fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                        fputs("R\n", kaydet); // oyuncunun Redo menüsünde olduğunu gösteren char kaydetme
                        for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                        {
                            for (j = 0; j < (boyut+4); j++)
                            {
                                fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                            }
                            fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                        }
                        for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                        {
                            for (j = 0; j < (boyut+4); j++)
                            {
                                fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                            }
                            fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                        }
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", bilgisayarOyuncu.puan, bilgisayarOyuncu.fazlaTas, bilgisayarOyuncu.tasA.tasSayisi, bilgisayarOyuncu.tasB.tasSayisi, bilgisayarOyuncu.tasC.tasSayisi, bilgisayarOyuncu.tasD.tasSayisi, bilgisayarOyuncu.tasE.tasSayisi, bilgisayarOyuncu.isim); // Oyuncu2'in bilgilerini kaydetme
                        fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                        fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                        exit(-1); // Program sonlandırılır.
                    }
                }
                menu = 0;
            }
            else if (menu == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
            {
                FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                fputs("C\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                fputs("U\n", kaydet); // oyuncunun Undo menüsünde olduğunu gösteren char kaydetme
                for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                {
                    for (j = 0; j < (boyut+4); j++)
                    {
                        fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                    }
                    fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                }
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", bilgisayarOyuncu.puan, bilgisayarOyuncu.fazlaTas, bilgisayarOyuncu.tasA.tasSayisi, bilgisayarOyuncu.tasB.tasSayisi, bilgisayarOyuncu.tasC.tasSayisi, bilgisayarOyuncu.tasD.tasSayisi, bilgisayarOyuncu.tasE.tasSayisi, bilgisayarOyuncu.isim); // Oyuncu2'in bilgilerini kaydetme
                fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                exit(-1); // Program sonlandırılır.
            }
            else // 1,2 ve 3 dışında değer girildiyse kullanıcı hatalı değer girmiştir.
            {
                menu = 5;
                printf("\nLütfen geçerli bir menü değeri giriniz.\n");
            }
        }
        sira += 1; // Turun sonraki oyuncuya geçmesi için sira değişkeni 1 artar.
    }
    while (oyunBittiMi(boyut, sonOyunTahtasi) == 0)
    {
        if ((sira%2) == 0) // sira değişkeninin 2 ile bölümünde kalan 0 ise ilk oyuncunun sırasıdır.
        {
            printf("\n%s oyuncusunun sırası!\n", Oyuncu1.isim);
            oyuncuBilgisiKopyala(&geciciOyuncu, Oyuncu1); // Oyuncu1'nin bilgilerini kaydetme, undo işleminde kullanılacak
        }
        else // Değilse ise bilgisayarın sırasıdır.
        {
            printf("\n%s oyuncusunun sırası!\n", bilgisayarOyuncu.isim);
        }
        printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
        oyunTahtasiKopyala(boyut, ilkOyunTahtasi, sonOyunTahtasi); // Oyun tahtasının ilk hâlini tutmak için ilkOyunTahtasi değişkenine sonOyunTahtasi değişkeni bilgilerini atıyoruz. Undo, Redo işlemlerinde kullanılacak. 
        oyunTahtasiYazdir(boyut, sonOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
        if ((sira%2)==0) // Bilgisayar olmayan oyuncunun sırasıysa menü açılır.
        {
            menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
            while (menu != 0) // Oyuncunun hamle yapmak ve kaydedip çıkmak arasında seçim yapmasına olanak veren menü
            {
                printf("\nYapmak istediğiniz işlemi seçiniz.\n1. Hamle Yap\n2. Kaydet ve Çık\nİşleminiz:"); // Kullanıcıdan yapmak istediği işlem için değer alma
                scanf("%d", &menu);
                if (menu == 1) // Kullanıcı 1 değerini girerse hamle yapmak istemektedir.
                {
                    hamleOynama = 0;
                    while(hamleOynama == 0)
                    {
                        printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                        scanf("%d%d", &tasSatir, &tasSutun);
                        printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                        scanf("%d%d", &hamleSatir, &hamleSutun);
                        tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                        tasSutun += 1;
                        hamleSatir += 1;
                        hamleSutun += 1;
                        hamleOynama = 0;
                        if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                        {
                            sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                            hamleOynama = 1;
                        }  
                        else
                        {
                            printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                        }
                    }
                    menu = 0;
                }
                else if (menu == 2) // Kullanıcı 2 değerini girerse kaydedip çıkmak istemektedir.
                {
                    FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                    kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                    fputs("C\n", kaydet); // oyuncuVsComputer modunda olduğuna dair bir char kaydetme
                    fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                    fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                    fputs("F\n", kaydet); // oyuncunun ilk hamle hakkında olduğunu gösteren char kaydetme
                    for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                    {
                        for (j = 0; j < (boyut+4); j++)
                        {
                            fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                        }
                        fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                    }
                    for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                    {
                        for (j = 0; j < (boyut+4); j++)
                        {
                            fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                        }
                        fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                    }
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", bilgisayarOyuncu.puan, bilgisayarOyuncu.fazlaTas, bilgisayarOyuncu.tasA.tasSayisi, bilgisayarOyuncu.tasB.tasSayisi, bilgisayarOyuncu.tasC.tasSayisi, bilgisayarOyuncu.tasD.tasSayisi, bilgisayarOyuncu.tasE.tasSayisi, bilgisayarOyuncu.isim); // Oyuncu2'in bilgilerini kaydetme
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                    fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                    exit(-1); // Program sonlandırılır.
                }
                else // Kullanıcı 1 veya 2 dışında değer girdiyse yanlış değer girmiştir.
                {
                    printf("\nLütfen menü için geçerli bir değer giriniz.\n");
                    menu = 5;
                }
            }
            printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
            printf("\nOyun Tahtasının İlk Hâli:\n"); // Oyun Tahtasının ilk ve son hâllerini yazdırma
            oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
            printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
            printf("\nOyun Tahtasının Son Hâli:\n");
            oyunTahtasiYazdir(boyut, sonOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
            menu = 5; // Her döngüde menüye girmek için menüyü 0'dan farklı bir değer veriyoruz.
            while (menu != 0)
            {
                printf("\nYapmak istediğiniz işlemi seçiniz.\n1. Turu Bitir\n2. Hamleyi Geri Al\n3. Kaydet ve Çık\nİşleminiz:"); // Kullanıcıdan yapmak istediği işlem için değer alma
                scanf("%d", &menu);
                if (menu == 1) // Kullanıcı 1 değerini girerse sonraki oyuncu geçilir.
                {
                    menu = 0;
                    printf("\nSonraki oyuncuya geçiliyor...\n");
                }
                else if (menu == 2) // Kullanıcı 2 değerini girerse hamleyi geri alma işlemine geçilir.
                {
                    printf("\nPC'ye Karşı\n\n"); // PC'ye karşı oynandığını ekrana yazdırma
                    printf("\nOyun Tahtasının İlk Hâli:\n");
                    oyunTahtasiYazdir(boyut, ilkOyunTahtasi, Oyuncu1, bilgisayarOyuncu);
                    undoRedo = 5;
                    while (undoRedo != 0)
                    {
                        printf("\nYapmak istediğiniz işlemi seçiniz.\n1.Yeni Hamle Yap\n2.Eski Hamleyi Yap.\n3.Kaydet ve Çık\nİşleminiz:");
                        scanf("%d", &undoRedo);
                        if (undoRedo == 1) // Kullanıcı 1 değerini girdiyse yeni hamle yapmak istemektedir.
                        {
                            hamleOynama = 0;
                            while(hamleOynama == 0)
                            {
                                printf("\nOynamak istediğiniz taşın koordinatlarını giriniz:\n"); // Oynanacak taşın koordinat bilgileri kullanıcıdan alınır.
                                scanf("%d%d", &tasSatir, &tasSutun);
                                printf("\nTaşı oynamak istediğiniz yerin koordinatlarını giriniz:\n"); // Taşın oynanacağı noktanın koordinat bilgileri kullanıcıdan alınır.
                                scanf("%d%d", &hamleSatir, &hamleSutun);
                                tasSatir += 1; // Oyun tahtasının dışı 2 hücreden oluştuğu için 1 değeri 2'ye, 2 değeri 3'e vs denk gelir. Bu nedenle kullanıcının girdiği değer 1 arttırılarak kullanılır.
                                tasSutun += 1;
                                hamleSatir += 1;
                                hamleSutun += 1;
                                hamleOynama = 0;
                                oyunTahtasiKopyala(boyut, sonOyunTahtasi, ilkOyunTahtasi); // ilkOyunTahtasi dizisindeki değerleri sonOyunTahtasi dizisine kopyalarız.
                                if (hamleGecerliMi(boyut,sonOyunTahtasi,tasSatir,tasSutun,hamleSatir,hamleSutun) == 1) // Girilen değerlerin hamle yapmak için uygun olup olmadığının kontrolü
                                {
                                    oyuncuBilgisiKopyala(&Oyuncu1, geciciOyuncu); // Eski hamleyi yapmadan önceki durumu gösterilir.
                                    sonOyunTahtasi = hamleYapma(boyut, sonOyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, &Oyuncu1);
                                    hamleOynama = 1;
                                }  
                                else
                                {
                                    printf("\nGirdiğiniz hamle geçersizdir. Lütfen başka bir değer giriniz.\n");
                                }
                            }
                            undoRedo = 0; // Menüden çıkmak için 0 yaparız.
                        }
                        else if (undoRedo == 2) // Kullanıcı 2 değerini girdiyse eski hamlesini istemektedir.
                        {
                            undoRedo = 0; // Ek işleme gerek yoktur. sonOyunTahtasi matrisinde eski hamle vardır. 0 yapıp çıkarız.
                        }
                        else if (undoRedo == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
                        {
                            FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                            kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                            fputs("C\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                            fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                            fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                            fputs("R\n", kaydet); // oyuncunun Redo menüsünde olduğunu gösteren char kaydetme
                            for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                            {
                                for (j = 0; j < (boyut+4); j++)
                                {
                                    fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                                }
                                fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                            }
                            for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                            {
                                for (j = 0; j < (boyut+4); j++)
                                {
                                    fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                                }
                                fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                            }
                            fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                            fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", bilgisayarOyuncu.puan, bilgisayarOyuncu.fazlaTas, bilgisayarOyuncu.tasA.tasSayisi, bilgisayarOyuncu.tasB.tasSayisi, bilgisayarOyuncu.tasC.tasSayisi, bilgisayarOyuncu.tasD.tasSayisi, bilgisayarOyuncu.tasE.tasSayisi, bilgisayarOyuncu.isim); // Oyuncu2'in bilgilerini kaydetme
                            fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                            fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                            exit(-1); // Program sonlandırılır.
                        }
                    }
                    menu = 0;
                }
                else if (menu == 3) // Kullanıcı 3 değerini girdiyse kaydedip çıkmak istemektedir.
                {
                    FILE * kaydet; // kaydet isimli dosya işlem değişkeni
                    kaydet = fopen("skippity.txt", "w"); // skippity.txt isimli dosyada yazma işlemi yapmak için dosyayı açtık.
                    fputs("C\n", kaydet); // oyuncuVsOyuncu modunda olduğuna dair bir char kaydetme
                    fprintf(kaydet, "%d\n", boyut); // Oyun tahtasının boyut bilgisini kaydetme
                    fprintf(kaydet, "%d\n", sira); // Hangi oyuncunun sırasının olduğunu kaydetme
                    fputs("U\n", kaydet); // oyuncunun Undo menüsünde olduğunu gösteren char kaydetme
                    for (i = 0; i < (boyut+4); i++) // ilkOyunTahtasi char dizisini kaydetme
                    {
                        for (j = 0; j < (boyut+4); j++)
                        {
                            fprintf(kaydet, "%c", ilkOyunTahtasi[i][j]);
                        }
                        fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                    }
                    for (i = 0; i < (boyut+4); i++) // sonOyunTahtasi char dizisini kaydetme
                    {
                        for (j = 0; j < (boyut+4); j++)
                        {
                            fprintf(kaydet, "%c", sonOyunTahtasi[i][j]);
                        }
                        fputs("\n", kaydet); // Her satır arasında yeni satıra geçmek için
                    }
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", Oyuncu1.puan, Oyuncu1.fazlaTas, Oyuncu1.tasA.tasSayisi, Oyuncu1.tasB.tasSayisi, Oyuncu1.tasC.tasSayisi, Oyuncu1.tasD.tasSayisi, Oyuncu1.tasE.tasSayisi, Oyuncu1.isim); // Oyuncu1'in bilgilerini kaydetme
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", bilgisayarOyuncu.puan, bilgisayarOyuncu.fazlaTas, bilgisayarOyuncu.tasA.tasSayisi, bilgisayarOyuncu.tasB.tasSayisi, bilgisayarOyuncu.tasC.tasSayisi, bilgisayarOyuncu.tasD.tasSayisi, bilgisayarOyuncu.tasE.tasSayisi, bilgisayarOyuncu.isim); // Oyuncu2'in bilgilerini kaydetme
                    fprintf(kaydet, "%d\n%d\n%d\n%d\n%d\n%d\n%d\n%s\n", geciciOyuncu.puan, geciciOyuncu.fazlaTas, geciciOyuncu.tasA.tasSayisi, geciciOyuncu.tasB.tasSayisi, geciciOyuncu.tasC.tasSayisi, geciciOyuncu.tasD.tasSayisi, geciciOyuncu.tasE.tasSayisi, geciciOyuncu.isim); // geciciOyuncu'nun bilgilerini kaydetme
                    fclose(kaydet); // Kaydetme işlemi bittiği için dosya kapatılır.
                    exit(-1); // Program sonlandırılır.
                }
                else // 1,2 ve 3 dışında değer girildiyse kullanıcı hatalı değer girmiştir.
                {
                    menu = 5;
                    printf("\nLütfen geçerli bir menü değeri giriniz.\n");
                }
            }
            sira += 1; // Turun sonraki oyuncuya geçmesi için sira değişkeni 1 artar.
        }
        else // sira değişkenin 2'ye bölümünden kalan 1 ise sıra bilgisayardadır.
        {
            bilgisayarMod(boyut, sonOyunTahtasi, &bilgisayarOyuncu, Oyuncu1);
            sira += 1; // Turun sonraki oyuncuya geçmesi için sira değişkeni 1 artar.
        }
    }
    printf(RED "\nOYUN BİTMİŞTİR!\n" RESET);
    skorTablosuYazdir(Oyuncu1, bilgisayarOyuncu);
}

void bilgisayarMod(int boyut, char** oyunTahtasi, oyuncu* pc, oyuncu Oyuncu1) // Agresif modda PC'nin yapacağı hamle fonksiyonu
{
    int i, j, k, l; // İç içe for döngüleri için kullanılacak değişkenler
    int hamle = 0; // Hamle sayısını tutmak için değişken
    int hamleMax = 0; // En fazla hamlenin olduğu değeri tutmak için değişken
    int tas = 0; // İstenilen taşın hamle sayısınu tutmak için değişken
    int tasMax = 0; // En fazla istenilen taşın olduğu değeri tutnak için değişken
    int tasSatir = 0, tasSutun = 0, hamleSatir = 0, hamleSutun = 0; // Maksimum taş alan hamlenin koordinat bilgilerini sağlamak için değişken, başta 0 atayarak if'ler içinde değer bulamazsak en çok taş alan hamleye geri döneceğiz.
    if (((pc->tasA.tasSayisi == 0) && (pc->tasB.tasSayisi > 0) && (pc->tasC.tasSayisi > 0) && (pc->tasD.tasSayisi > 0) && (pc->tasE.tasSayisi > 0)) || ((Oyuncu1.tasA.tasSayisi == 0) && (Oyuncu1.tasB.tasSayisi > 0) && (Oyuncu1.tasC.tasSayisi > 0) && (Oyuncu1.tasD.tasSayisi > 0) && (Oyuncu1.tasE.tasSayisi > 0))) // pc oyuncusunda tek A taşı eksikse veya Oyuncu1 oyuncusunun tek A taşı eksikse pc oyuncusu A taşlarını toplamayı öncelik edenir.
    {
        for (i = 2; i < (boyut+2); i++) // tasSatir için for
        {
            for (j = 2; j < (boyut+2); j++) // tasSutun için for
            {
                for (k = 2; k < (boyut+2); k++) // hamleSatir için for
                {
                    for (l = 2; l < (boyut+2); l++) // hamleSutun için for
                    {
                        if (hamleGecerliMi(boyut, oyunTahtasi, i, j, k, l) == 1) // Hamle yapılabilir mi diye kontrol yapıyoruz
                        {
                            tas = tasHamleSayisi(boyut, oyunTahtasi, i, j, k, l, 'A'); // Her durumdaki hamle sayısının kontrolünü yapma
                            if (tasMax < tas) // hamle sayısı maksimum hamle sayımızdan büyükse yeni hamleMax elimizdeki hamle sayısı olur.
                            {
                                tasMax = tas; // tasMax güncelleme;
                                tasSatir = i; // tas ve hamle için koordinat bilgilerini güncelleme
                                tasSutun = j;
                                hamleSatir = k;
                                hamleSutun = l;
                            }
                        }
                    }
                }
            }
        } // Bu for döngüleri sonucu en fazla taş sayısının olduğu (en fazla taşın alındığı) koordinat dizisini buluruz.
    }
    else if (((pc->tasA.tasSayisi > 0) && (pc->tasB.tasSayisi == 0) && (pc->tasC.tasSayisi > 0) && (pc->tasD.tasSayisi > 0) && (pc->tasE.tasSayisi > 0)) || ((Oyuncu1.tasA.tasSayisi > 0) && (Oyuncu1.tasB.tasSayisi == 0) && (Oyuncu1.tasC.tasSayisi > 0) && (Oyuncu1.tasD.tasSayisi > 0) && (Oyuncu1.tasE.tasSayisi > 0))) // pc oyuncusunda tek B taşı eksikse veya Oyuncu1 oyuncusunun tek B taşı eksikse pc oyuncusu B taşlarını toplamayı öncelik edenir.
    {
        for (i = 2; i < (boyut+2); i++) // tasSatir için for
        {
            for (j = 2; j < (boyut+2); j++) // tasSutun için for
            {
                for (k = 2; k < (boyut+2); k++) // hamleSatir için for
                {
                    for (l = 2; l < (boyut+2); l++) // hamleSutun için for
                    {
                        if (hamleGecerliMi(boyut, oyunTahtasi, i, j, k, l) == 1) // Hamle yapılabilir mi diye kontrol yapıyoruz
                        {
                            tas = tasHamleSayisi(boyut, oyunTahtasi, i, j, k, l, 'B'); // Her durumdaki hamle sayısının kontrolünü yapma
                            if (tasMax < tas) // hamle sayısı maksimum hamle sayımızdan büyükse yeni hamleMax elimizdeki hamle sayısı olur.
                            {
                                tasMax = tas; // tasMax güncelleme;
                                tasSatir = i; // tas ve hamle için koordinat bilgilerini güncelleme
                                tasSutun = j;
                                hamleSatir = k;
                                hamleSutun = l;
                            }
                        }
                    }
                }
            }
        } // Bu for döngüleri sonucu en fazla taş sayısının olduğu (en fazla taşın alındığı) koordinat dizisini buluruz.
    }
    else if (((pc->tasA.tasSayisi > 0) && (pc->tasB.tasSayisi > 0) && (pc->tasC.tasSayisi == 0) && (pc->tasD.tasSayisi > 0) && (pc->tasE.tasSayisi > 0)) || ((Oyuncu1.tasA.tasSayisi > 0) && (Oyuncu1.tasB.tasSayisi > 0) && (Oyuncu1.tasC.tasSayisi == 0) && (Oyuncu1.tasD.tasSayisi > 0) && (Oyuncu1.tasE.tasSayisi > 0))) // pc oyuncusunda tek C taşı eksikse veya Oyuncu1 oyuncusunun tek C taşı eksikse pc oyuncusu C taşlarını toplamayı öncelik edenir.
    {
        for (i = 2; i < (boyut+2); i++) // tasSatir için for
        {
            for (j = 2; j < (boyut+2); j++) // tasSutun için for
            {
                for (k = 2; k < (boyut+2); k++) // hamleSatir için for
                {
                    for (l = 2; l < (boyut+2); l++) // hamleSutun için for
                    {
                        if (hamleGecerliMi(boyut, oyunTahtasi, i, j, k, l) == 1) // Hamle yapılabilir mi diye kontrol yapıyoruz
                        {
                            tas = tasHamleSayisi(boyut, oyunTahtasi, i, j, k, l, 'C'); // Her durumdaki hamle sayısının kontrolünü yapma
                            if (tasMax < tas) // hamle sayısı maksimum hamle sayımızdan büyükse yeni hamleMax elimizdeki hamle sayısı olur.
                            {
                                tasMax = tas; // tasMax güncelleme;
                                tasSatir = i; // tas ve hamle için koordinat bilgilerini güncelleme
                                tasSutun = j;
                                hamleSatir = k;
                                hamleSutun = l;
                            }
                        }
                    }
                }
            }
        } // Bu for döngüleri sonucu en fazla taş sayısının olduğu (en fazla taşın alındığı) koordinat dizisini buluruz.
    }
    else if (((pc->tasA.tasSayisi > 0) && (pc->tasB.tasSayisi > 0) && (pc->tasC.tasSayisi > 0) && (pc->tasD.tasSayisi == 0) && (pc->tasE.tasSayisi > 0)) || ((Oyuncu1.tasA.tasSayisi > 0) && (Oyuncu1.tasB.tasSayisi > 0) && (Oyuncu1.tasC.tasSayisi > 0) && (Oyuncu1.tasD.tasSayisi == 0) && (Oyuncu1.tasE.tasSayisi > 0))) // pc oyuncusunda tek D taşı eksikse veya Oyuncu1 oyuncusunun tek D taşı eksikse pc oyuncusu D taşlarını toplamayı öncelik edenir.
    {
        for (i = 2; i < (boyut+2); i++) // tasSatir için for
        {
            for (j = 2; j < (boyut+2); j++) // tasSutun için for
            {
                for (k = 2; k < (boyut+2); k++) // hamleSatir için for
                {
                    for (l = 2; l < (boyut+2); l++) // hamleSutun için for
                    {
                        if (hamleGecerliMi(boyut, oyunTahtasi, i, j, k, l) == 1) // Hamle yapılabilir mi diye kontrol yapıyoruz
                        {
                            tas = tasHamleSayisi(boyut, oyunTahtasi, i, j, k, l, 'D'); // Her durumdaki hamle sayısının kontrolünü yapma
                            if (tasMax < tas) // hamle sayısı maksimum hamle sayımızdan büyükse yeni hamleMax elimizdeki hamle sayısı olur.
                            {
                                tasMax = tas; // tasMax güncelleme;
                                tasSatir = i; // tas ve hamle için koordinat bilgilerini güncelleme
                                tasSutun = j;
                                hamleSatir = k;
                                hamleSutun = l;
                            }
                        }
                    }
                }
            }
        } // Bu for döngüleri sonucu en fazla taş sayısının olduğu (en fazla taşın alındığı) koordinat dizisini buluruz.
    }
    else if (((pc->tasA.tasSayisi > 0) && (pc->tasB.tasSayisi > 0) && (pc->tasC.tasSayisi > 0) && (pc->tasD.tasSayisi > 0) && (pc->tasE.tasSayisi == 0)) || ((Oyuncu1.tasA.tasSayisi > 0) && (Oyuncu1.tasB.tasSayisi > 0) && (Oyuncu1.tasC.tasSayisi > 0) && (Oyuncu1.tasD.tasSayisi > 0) && (Oyuncu1.tasE.tasSayisi == 0))) // pc oyuncusunda tek E taşı eksikse veya Oyuncu1 oyuncusunun tek E taşı eksikse pc oyuncusu E taşlarını toplamayı öncelik edenir.
    {
        for (i = 2; i < (boyut+2); i++) // tasSatir için for
        {
            for (j = 2; j < (boyut+2); j++) // tasSutun için for
            {
                for (k = 2; k < (boyut+2); k++) // hamleSatir için for
                {
                    for (l = 2; l < (boyut+2); l++) // hamleSutun için for
                    {
                        if (hamleGecerliMi(boyut, oyunTahtasi, i, j, k, l) == 1) // Hamle yapılabilir mi diye kontrol yapıyoruz
                        {
                            tas = tasHamleSayisi(boyut, oyunTahtasi, i, j, k, l, 'E'); // Her durumdaki hamle sayısının kontrolünü yapma
                            if (tasMax < tas) // hamle sayısı maksimum hamle sayımızdan büyükse yeni hamleMax elimizdeki hamle sayısı olur.
                            {
                                tasMax = tas; // tasMax güncelleme;
                                tasSatir = i; // tas ve hamle için koordinat bilgilerini güncelleme
                                tasSutun = j;
                                hamleSatir = k;
                                hamleSutun = l;
                            }
                        }
                    }
                }
            }
        } // Bu for döngüleri sonucu en fazla taş sayısının olduğu (en fazla taşın alındığı) koordinat dizisini buluruz.
    }
    else // Yukarıdakilerin hiçbir sağlanmıyorsa en çok taş alacak hamleyi bulacağız.
    {
        for (i = 2; i < (boyut+2); i++) // tasSatir için for
        {
            for (j = 2; j < (boyut+2); j++) // tasSutun için for
            {
                for (k = 2; k < (boyut+2); k++) // hamleSatir için for
                {
                    for (l = 2; l < (boyut+2); l++) // hamleSutun için for
                    {
                        if (hamleGecerliMi(boyut, oyunTahtasi, i, j, k, l) == 1) // Hamle yapılabilir mi diye kontrol yapıyoruz
                        {
                            hamle = hamleSayisi(boyut, oyunTahtasi, i, j, k, l); // Her durumdaki hamle sayısının kontrolünü yapma
                            if (hamleMax < hamle) // hamle sayısı maksimum hamle sayımızdan büyükse yeni hamleMax elimizdeki hamle sayısı olur.
                            {
                                hamleMax = hamle; // hamleMax güncelleme;
                                tasSatir = i; // tas ve hamle için koordinat bilgilerini güncelleme
                                tasSutun = j;
                                hamleSatir = k;
                                hamleSutun = l;
                            }
                        }
                    }
                }
            }
        } // Bu for döngüleri sonucu en fazla hamle sayısının olduğu (en fazla taşın alındığı) koordinat dizisini buluruz.
    }
    if (((tasSatir < 2) || (tasSatir > (boyut+2))) && ((tasSutun < 2) || (tasSutun > (boyut+2))) && ((hamleSatir < 2) || (hamleSatir > (boyut+2))) && ((hamleSutun < 2) || (hamleSutun > (boyut+2)))) // Taş kontrollerinde istenilen taşı alan hamle yoksa tüm değerler 0 olarak kalır, eğer istenilen taş yoksa en fazla taşın alındığı hamle taktiğine dönüş yapılır.
    {
        for (i = 2; i < (boyut+2); i++) // tasSatir için for
        {
            for (j = 2; j < (boyut+2); j++) // tasSutun için for
            {
                for (k = 2; k < (boyut+2); k++) // hamleSatir için for
                {
                    for (l = 2; l < (boyut+2); l++) // hamleSutun için for
                    {
                        if (hamleGecerliMi(boyut, oyunTahtasi, i, j, k, l) == 1) // Hamle yapılabilir mi diye kontrol yapıyoruz
                        {
                            hamle = hamleSayisi(boyut, oyunTahtasi, i, j, k, l); // Her durumdaki hamle sayısının kontrolünü yapma
                            if (hamleMax < hamle) // hamle sayısı maksimum hamle sayımızdan büyükse yeni hamleMax elimizdeki hamle sayısı olur.
                            {
                                hamleMax = hamle; // hamleMax güncelleme;
                                tasSatir = i; // tas ve hamle için koordinat bilgilerini güncelleme
                                tasSutun = j;
                                hamleSatir = k;
                                hamleSutun = l;
                            }
                        }
                    }
                }
            }
        } // Bu for döngüleri sonucu en fazla hamle sayısının olduğu (en fazla taşın alındığı) koordinat dizisini buluruz.
    }
    oyunTahtasi = hamleYapma(boyut, oyunTahtasi, tasSatir, tasSutun, hamleSatir, hamleSutun, pc); // Elimizdeki koordinatlarla hamle yapma
}

void anaMenu() // main fonksiyonu içindeki menü için fonksiyon
{
    int menu = 0, icmenu = 0; // Menü işlemlerinde kullanılacak değişkenler
    char dosyaKarakter; // Kayıtlı oyundan devam etme işleminde hangi oyun modunda olduğuna dair bilgiyi kontrol etmek için kullanılacak değişken
    int boyut; // Kullanıcıdan alınan boyut bilgisini tutmak için değişken
    char *oyuncu1, *oyuncu2; // Oyuncu isimlerini tutmak için değişken
    oyuncu1 = (char*)calloc(10, sizeof(char)); // Oyuncu isimlerini tutmak için kullanılacak char dizilerinin boyut tanımlaması
    oyuncu2 = (char*)calloc(10, sizeof(char));
    while (menu != 4) // while döngüsü ile menüler arası kesintisiz gezinti sağlanır. 
    {
        printf(RED "\n\t\tS" GREEN "K" YELLOW "I" BLUE "P" PURPLE "P" RED "I" GREEN "T" YELLOW "Y\n" RESET); // Ekrana SKIPPITY yazdırma
        printf(BLUE "\n1. Devam Et\n\n" GREEN "2. Yeni Oyun\n\n" PURPLE "3. Kurallar\n\n" RED "4. Çıkış\n\n" YELLOW "Yapımcı: Gürsel Uyanık\n\n" RESET "Yapmak istediğiniz işlemin başındaki sayıyı giriniz: ");
        scanf("%d", &menu);
        if (menu == 1) // Kullanıcı 1 değerini girdiyse kayıtlı oyuna devam etmek istiyordur.
        {
            FILE * oku; // Dosya okumak için FILE türünde oku isimli değişken oluşturma
            oku = fopen("skippity.txt", "r");
            if (oku != NULL) // NULL değilse dosya vardır ve okunmuş demektir.
            {
                fscanf(oku, "%c", &dosyaKarakter); // dosyaKarakter değişkenine skippity.txt dosyasındaki ilk char değerini atıyoruz.
                if (dosyaKarakter == 'P') // dosyaKarakter 'P'ye eşit ise oyuncuVsOyuncu modundadır.
                {
                    oyuncuVsOyuncuDevam();
                }
                else if (dosyaKarakter == 'C') // dosyaKarakter 'C'ye eşit ise oyuncuVsComputer modundadır.
                {
                    oyuncuVsComputerDevam();
                }
                else // Hiçbiri değilse dosya hatalıdır.
                {
                    printf(RED "\nVarolan Dosya Hatalıdır.\n" RESET);
                }
            }
            else // NULL ise demek ki dosya yoktur.
            {
                printf(RED "\nKayıt Dosyası Bulunamamıştır.\n" RESET);
            }
            fclose(oku); // Dosya ile iş bittikten sonra dosyayı kapatıyoruz.
        }
        else if (menu == 2) // Kullanıcı 2 değerini girdiyse yeni oyuna başlamak istiyordur.
        {
            icmenu = 0; // Tekrar menüye girerken 3 değerinde takılmaması için while'a girmeden önce 0 değerini atarız.
            while (icmenu != 3) // Yanlış değer girilmesi durumunda menüde kalınması için while döngüsü
            {
                printf(GREEN "\nHangi oyun modunda oynamak istediğinizi seçiniz.\n\n" RED "1. Bilgisayara Karşı (Otomatik)\n\n" BLUE "2. Oyuncuya Karşı(Manuel)\n\n" YELLOW "3. Ana Menüye Dön\n\n" RESET "Yapmak istediğiniz işlemin başındaki sayıyı giriniz: ");
                scanf("%d", &icmenu);
                if (icmenu == 1) // oyuncuVsComputer modu başlatılır
                {
                    printf(GREEN "\nKare şeklindeki oyun tahtasının kenar uzunluğu bilgisini giriniz: " RESET);
                    scanf("%d", &boyut);
                    printf(RED "\nOyuncunun takma adını giriniz: " RESET);
                    scanf("%s", oyuncu1);
                    oyuncuVsComputer(boyut, oyuncu1);
                    icmenu = 3;
                }
                else if (icmenu == 2) // oyuncuVsOyuncu modu başlatılır
                {
                    printf(GREEN "\nKare şeklindeki oyun tahtasının kenar uzunluğu bilgisini giriniz: " RESET);
                    scanf("%d", &boyut);
                    printf(RED "\n1. oyuncunun takma adını giriniz: " RESET);
                    scanf("%s", oyuncu1);
                    printf(YELLOW "\n2. oyuncunun takma adını giriniz: " RESET);
                    scanf("%s", oyuncu2);
                    oyuncuVsOyuncu(boyut, oyuncu1, oyuncu2);
                    icmenu = 3;
                }
                else if (menu != 3) // 1 ve 2 dışında 3 hariç değer girildiyse hatalı değer girilmiş demektir.
                {
                    printf(RED "\nLütfen menü için uygun bir değer giriniz.\n" RESET);
                }
            }    
        }
        else if (menu == 3) // Kullanıcı 3 değerini girdiyse kuralları görmek istiyordur.
        {
            printf(PURPLE "\nOyuncu İsimleri en fazla 9 karakter içermelidir.\n\nOyunun kuralları orijinal Skippity ile aynıdır. Bu programda en fazla iki oyuncu ile oynanabilmektedir.\n\nOyundan istenildiği durumlarda kaydedilip çıkılabilmektedir.\n" RESET);
        }
        else if (menu != 4) // Kullanıcı yukarıdaki değerler ve 4 hariç değer girdiyse hatalı değer girmiş demektir.
        {
            printf(RED "\nLütfen menü için uygun bir değer giriniz.\n" RESET);
        }
    }
    printf(RED "\nProgramdan Çıkış Yapılıyor...\n\n" RESET);
}

/*
AÇIKLAMA

Kayıt dosyasının adı "Skippity.txt"dir.
txt dosyasında;
İlk satır oyun türünü temsil etmektedir. P: oyuncuVsOyuncu, C: oyuncuVsBilgisayar
İkinci satırdaki değer tahtanın boyut bilgisidir.
Üçüncü satırdaki değer oyuncu sırası belirlemek için kullanılan değişkendir.
Dördüncü satırdaki char değeri oyuncunun hangi menüde olduğunu gösterir. F: İlk hamle, U: Undo, R: Redo menülerindedir.
Daha sonraki değerler ilkOyunTahtasi ve sonOyunTahtasi dizilerinin değerlerini ve oyuncu verilerini tutmak için kullanılır.

Fonksiyonlar, algoritmalar için açıklama satırları eklenmiştir. 

Video Linki: https://youtu.be/Z3vyzi8iNa4?feature=shared
*/