#include "TUBES.h"

int main() {
    ListFilm L;
    createList(L);

    int pilih;
    string idFilm, idJadwal;
    Film F;
    Jadwal J;
    adrFilm P;
    adrJadwal C, termurah;
    adrFilm filmPemilik;

    pilih = -1;

    while (pilih != 0) {
        cout << "============================================";
        cout << "         \n SISTEM MANAJEMEN BIOSKOP           " << endl;
        cout << "============================================" << endl;
        cout << "  1  Tambah Film                        " << endl;
        cout << "  2  Tampilkan Semua Film               " << endl;
        cout << "  3  Cari Film                          " << endl;
        cout << "  4  Hapus Film                         " << endl;
        cout << "  5  Tambah Jadwal Film                 " << endl;
        cout << "  6  Tampilkan Jadwal Film              " << endl;
        cout << "  7  Cari Jadwal                        " << endl;
        cout << "  8  Hapus Jadwal                       " << endl;
        cout << "  9  Hitung Jumlah Jadwal Film          " << endl;
        cout << "  10 Cari Jadwal Termurah               " << endl;
        cout << "  0  Keluar                             " << endl;
        cout << "============================================" << endl;
        cout << "Masukkan pilihan menu: ";
        cin >> pilih;

        if (pilih == 1) {
            cout << "\n========== TAMBAH FILM ==========" << endl;

            cout << "ID Film       : ";
            cin >> F.idFilm;

            if (findParent(L, F.idFilm) != NULL) {
                cout << "ID Film sudah digunakan!" << endl;
            } else {
                cout << "Judul Film    : ";
                cin >> ws;
                getline(cin, F.judul);

                cout << "Genre Film    : ";
                getline(cin, F.genre);

                cout << "Durasi Film   : ";
                cin >> F.durasi;

                insertParent(L, createParent(F));

                cout << "\nFilm berhasil ditambahkan!" << endl;
            }
        }

        else if (pilih == 2) {
            cout << "\n========== DAFTAR SEMUA FILM ==========" << endl;
            printAll(L);
        }

        else if (pilih == 3) {
            cout << "\n========== CARI FILM ==========" << endl;

            cout << "Masukkan ID Film: ";
            cin >> idFilm;

            P = findParent(L, idFilm);

            if (P != NULL) {
                cout << "\nFilm berhasil ditemukan!" << endl;
                cout << "ID Film  : " << P->info.idFilm << endl;
                cout << "Judul    : " << P->info.judul << endl;
                cout << "Genre    : " << P->info.genre << endl;
                cout << "Durasi   : " << P->info.durasi << " menit" << endl;
            } else {
                cout << "Film tidak ditemukan!" << endl;
            }
        }

        else if (pilih == 4) {
            cout << "\n========== HAPUS FILM ==========" << endl;

            cout << "Masukkan ID Film: ";
            cin >> idFilm;

            if (deleteParent(L, idFilm)) {
                cout << "Film dan seluruh jadwal berhasil dihapus!" << endl;
            } else {
                cout << "Film tidak ditemukan!" << endl;
            }
        }

        else if (pilih == 5) {
            cout << "\n========== TAMBAH JADWAL FILM ==========" << endl;

            cout << "ID Film       : ";
            cin >> idFilm;

            P = findParent(L, idFilm);

            if (P != NULL) {
                cout << "ID Jadwal     : ";
                cin >> J.idJadwal;

                C = findChild(P, J.idJadwal);

                if (C != NULL) {
                    cout << "ID Jadwal sudah digunakan!" << endl;
                } else {
                    cout << "Studio        : ";
                    cin >> ws;
                    getline(cin, J.studio);

                    cout << "Jam Tayang    : ";
                    cin >> J.jam;

                    cout << "Harga Tiket   : ";
                    cin >> J.harga;

                    insertChild(P, createChild(J));

                    cout << "\nJadwal berhasil ditambahkan!" << endl;
                }
            } else {
                cout << "Film tidak ditemukan!" << endl;
            }
        }

        else if (pilih == 6) {
            cout << "\n========== TAMPILKAN JADWAL ==========" << endl;

            cout << "Masukkan ID Film: ";
            cin >> idFilm;

            P = findParent(L, idFilm);

            if (P != NULL) {
                cout << "\nJudul Film: " << P->info.judul << endl;
                printChild(P);
            } else {
                cout << "Film tidak ditemukan!" << endl;
            }
        }

        else if (pilih == 7) {
            cout << "\n========== CARI JADWAL ==========" << endl;

            cout << "ID Film       : ";
            cin >> idFilm;

            P = findParent(L, idFilm);

            if (P != NULL) {
                cout << "ID Jadwal     : ";
                cin >> idJadwal;

                C = findChild(P, idJadwal);

                if (C != NULL) {
                    cout << "\nJadwal ditemukan!" << endl;
                    cout << "Film    : " << P->info.judul << endl;
                    cout << "Studio  : " << C->info.studio << endl;
                    cout << "Jam     : " << C->info.jam << endl;
                    cout << "Harga   : Rp" << C->info.harga << endl;
                } else {
                    cout << "Jadwal tidak ditemukan!" << endl;
                }
            } else {
                cout << "Film tidak ditemukan!" << endl;
            }
        }

        else if (pilih == 8) {
            cout << "\n========== HAPUS JADWAL ==========" << endl;

            cout << "ID Film       : ";
            cin >> idFilm;

            P = findParent(L, idFilm);

            if (P != NULL) {
                cout << "ID Jadwal     : ";
                cin >> idJadwal;

                if (deleteChild(P, idJadwal)) {
                    cout << "Jadwal berhasil dihapus!" << endl;
                } else {
                    cout << "Jadwal tidak ditemukan!" << endl;
                }
            } else {
                cout << "Film tidak ditemukan!" << endl;
            }
        }

        else if (pilih == 9) {
            cout << "\n========== JUMLAH JADWAL FILM ==========" << endl;

            P = L.first;

            if (P == NULL) {
                cout << "Belum ada film!" << endl;
            }

            while (P != NULL) {
                cout << "Film: " << P->info.judul << endl;
                cout << "Jumlah Jadwal: " << hitungJadwal(P) << endl;
                cout << "----------------------------------------" << endl;

                P = P->next;
            }
        }

        else if (pilih == 10) {
            cout << "\n========== JADWAL TERMURAH ==========" << endl;

            filmPemilik = NULL;
            termurah = cariJadwalTermurah(L, filmPemilik);

            if (termurah != NULL) {
                cout << "Film    : " << filmPemilik->info.judul << endl;
                cout << "Studio  : " << termurah->info.studio << endl;
                cout << "Jam     : " << termurah->info.jam << endl;
                cout << "Harga   : Rp" << termurah->info.harga << endl;
            } else {
                cout << "Belum ada jadwal film!" << endl;
            }
        }

        else if (pilih == 0) {
            cout << "\n============================================" << endl;
            cout << "       TERIMA KASIH TELAH BERKUNJUNG       " << endl;
            cout << "              BIOSKOP XXI                  " << endl;
            cout << "============================================" << endl;
        }

        else {
            cout << "\nPilihan tidak valid! Silakan coba lagi." << endl;
        }
    }

    return 0;
}
