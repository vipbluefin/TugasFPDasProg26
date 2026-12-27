#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

#define MAX 500
#define FILE_NAME "inventory.txt"

typedef struct {
    char kelompok[30];
    char nama[100];
    char deskripsi[200];
    int harga;
} Barang;

Barang data[MAX];
int jumlah = 0;

char *kategori[]={
    "Semen",
    "Cat",
    "Keramik",
    "Sanitasi",
    "Elektronik"
};

void hapusNewline(char teks[]){
    teks[strcspn(teks, "\n")] = '\0';
}

void inputTeks(char teks[], int ukuran){
    fgets(teks, ukuran, stdin);
    hapusNewline(teks);
}

void simpanFile(){
    FILE *file = fopen(FILE_NAME, "w");

    if (file == NULL){
        printf("Gagal membuka file!\n");
        return;
    }

    for (int i = 0; i < jumlah; i++){
        fprintf(file, "%s|%s|%s|%d\n",
            data[i].kelompok,
            data[i].nama,
            data[i].deskripsi,
            data[i].harga);
    }

    fclose(file);
}

void bacaFile(){
    FILE *file = fopen(FILE_NAME, "r");
    char baris[500];

    jumlah = 0;

    if (file == NULL){
        return;
    }

    while (fgets(baris, sizeof(baris), file) != NULL
           && jumlah < MAX){

        if (sscanf(baris, "%29[^|]|%99[^|]|%199[^|]|%d",
            data[jumlah].kelompok,
            data[jumlah].nama,
            data[jumlah].deskripsi,
            &data[jumlah].harga) == 4){

            jumlah++;
        }
    }

    fclose(file);
}

int pilihKategori(){
    int pilihan;

    printf("\nPilih Kelompok Barang:\n");

    for (int i = 0; i < 5; i++){
        printf("%d. %s\n", i + 1, kategori[i]);
    }

    printf("Pilihan: ");
    scanf("%d", &pilihan);
    getchar();

    if (pilihan < 1 || pilihan > 5){
        printf("Kategori tidak valid!\n");
        return -1;
    }

    return pilihan - 1;
}

void tambahData(){
    system("cls");

    if (jumlah >= MAX){
        printf("Inventory sudah penuh!\n");
        return;
    }

    printf("===== TAMBAH DATA =====\n");

    int pilih = pilihKategori();

    if (pilih == -1){
        return;
    }

    strcpy(data[jumlah].kelompok, kategori[pilih]);

    printf("Nama Barang: ");
    inputTeks(data[jumlah].nama, 100);

    printf("Deskripsi: ");
    inputTeks(data[jumlah].deskripsi, 200);

    printf("Harga: ");
    scanf("%d", &data[jumlah].harga);
    getchar();

    if (data[jumlah].harga < 0){
        printf("Harga tidak valid!\n");
        return;
    }

    jumlah++;
    simpanFile();

    printf("\nData berhasil ditambahkan!\n");
}

void tampilkanData(){
    system("cls");

    printf("===== DAFTAR INVENTORY =====\n");

    for (int k = 0; k < 5; k++){
        printf("\n--- %s ---\n", kategori[k]);

        int ditemukan = 0;

        for (int i = 0; i < jumlah; i++){
            if (strcmp(data[i].kelompok, kategori[k]) == 0){

                printf("Nama      : %s\n", data[i].nama);
                printf("Deskripsi : %s\n", data[i].deskripsi);
                printf("Harga     : Rp%d\n", data[i].harga);
                printf("--------------------------\n");

                ditemukan = 1;
            }
        }

        if (!ditemukan){
            printf("Belum ada barang.\n");
        }
    }
}

void ubahData(){
    system("cls");

    printf("===== UBAH DATA =====\n");

    if (jumlah == 0){
        printf("Belum ada data barang!\n");
        return;
    }

    for (int i = 0; i < jumlah; i++){
        printf("%d. %s - %s\n",
            i + 1,
            data[i].kelompok,
            data[i].nama);
    }

    int nomor;

    printf("\nPilih nomor barang: ");
    scanf("%d", &nomor);
    getchar();

    if (nomor < 1 || nomor > jumlah){
        printf("Nomor tidak valid!\n");
        return;
    }

    int i = nomor - 1;

    printf("\nNama baru (Enter untuk tetap): ");
    char teks[200];
    inputTeks(teks, sizeof(teks));

    if (strlen(teks) > 0){
        strcpy(data[i].nama, teks);
    }

    printf("Deskripsi baru (Enter untuk tetap): ");
    inputTeks(teks, sizeof(teks));

    if (strlen(teks) > 0){
        strcpy(data[i].deskripsi, teks);
    }

    printf("Harga baru (0 untuk tetap): ");
    int hargaBaru;
    scanf("%d", &hargaBaru);
    getchar();

    if (hargaBaru > 0){
        data[i].harga = hargaBaru;
    }

    simpanFile();

    printf("\nData berhasil diubah!\n");
}

void hapusData(){
    system("cls");

    printf("===== HAPUS DATA =====\n");

    if (jumlah == 0){
        printf("Belum ada data barang!\n");
        return;
    }

    for (int i = 0; i < jumlah; i++){
        printf("%d. %s - %s\n",
            i + 1,
            data[i].kelompok,
            data[i].nama);
    }

    int nomor;

    printf("\nPilih nomor barang yang dihapus: ");
    scanf("%d", &nomor);
    getchar();

    if (nomor < 1 || nomor > jumlah){
        printf("Nomor tidak valid!\n");
        return;
    }

    for (int i = nomor - 1; i < jumlah - 1; i++){
        data[i] = data[i + 1];
    }

    jumlah--;

    simpanFile();

    printf("\nData berhasil dihapus!\n");
}

void menuUtama(){
    char *menu[] = {
        "(T) Tambah Data",
        "(U) Ubah Data",
        "(H) Hapus Data",
        "(L) Tampilkan Data",
        "(K) Keluar"
    };

    int pilihan = 0;
    int keluar = 0;

    while (!keluar){
        system("cls");

        printf("=================================\n");
        printf("     INVENTORY TOKO BANGUNAN\n");
        printf("=================================\n\n");

        for (int i = 0; i < 5; i++){
            if (i == pilihan){
                printf(" >> %s <<\n", menu[i]);
            } else {
                printf("    %s\n", menu[i]);
            }
        }

        printf("\nGunakan PANAH ATAS/BAWAH dan ENTER.\n");
        printf("Atau tekan tombol T, U, H, L, K.\n");

        int tombol = getch();

        if (tombol == 0 || tombol == 224){
            tombol = getch();

            if (tombol == 72){
                pilihan--;

                if (pilihan < 0){
                    pilihan = 4;
                }
            }

            else if (tombol == 80){
                pilihan++;

                if (pilihan > 4){
                    pilihan = 0;
                }
            }
        }

        else if (tombol == 13){
            switch (pilihan){
                case 0:
                    tambahData();
                    break;

                case 1:
                    ubahData();
                    break;

                case 2:
                    hapusData();
                    break;

                case 3:
                    tampilkanData();
                    break;

                case 4:
                    keluar = 1;
                    break;
            }

            if (!keluar){
                printf("\nTekan tombol apa saja untuk kembali...");
                getch();
            }
        }

        else {
            switch (tombol){
                case 't':
                case 'T':
                    tambahData();
                    break;

                case 'u':
                case 'U':
                    ubahData();
                    break;

                case 'h':
                case 'H':
                    hapusData();
                    break;

                case 'l':
                case 'L':
                    tampilkanData();
                    break;

                case 'k':
                case 'K':
                    keluar = 1;
                    break;
            }

            if (!keluar){
                printf("\nTekan tombol apa saja untuk kembali...");
                getch();
            }
        }
    }
}

int main(){
    bacaFile();
    menuUtama();

    system("cls");
    printf("Terima kasih telah menggunakan aplikasi!\n");

    return 0;
}
