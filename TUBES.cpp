#include "TUBES.h"

void createList(ListFilm &L) {
    L.first = NULL;
}

adrFilm createParent(Film x) {
    adrFilm P = new elmFilm;
    P->info = x;
    P->next = NULL;
    P->firstChild = NULL;
    return P;
}

void insertParent(ListFilm &L, adrFilm P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrFilm Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrFilm findParent(ListFilm L, string idFilm) {
    adrFilm P = L.first;
    while (P != NULL) {
        if (P->info.idFilm == idFilm) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

bool deleteParent(ListFilm &L, string idFilm) {
    adrFilm P = L.first;
    adrFilm prev = NULL;
    while (P != NULL && P->info.idFilm != idFilm) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) {
        return false;
    }
    while (P->firstChild != NULL) {
        adrJadwal C = P->firstChild;
        P->firstChild = C->next;
        delete C;
    }
    if (prev == NULL) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }
    delete P;
    return true;
}

void printParent(ListFilm L) {
    if (L.first == NULL) {
        cout << "List film kosong" << endl;
        return;
    }
    adrFilm P = L.first;
    int no = 1;
    while (P != NULL) {
        cout << no << ". [" << P->info.idFilm << "] " << P->info.judul
             << " | " << P->info.genre << " | " << P->info.durasi << " menit" << endl;
        P = P->next;
        no++;
    }
}

adrJadwal createChild(Jadwal x) {
    adrJadwal C = new elmJadwal;
    C->info = x;
    C->next = NULL;
    return C;
}

void insertChild(adrFilm P, adrJadwal C) {
    if (P->firstChild == NULL) {
        P->firstChild = C;
    } else {
        adrJadwal Q = P->firstChild;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

adrJadwal findChild(adrFilm P, string idJadwal) {
    adrJadwal C = P->firstChild;
    while (C != NULL) {
        if (C->info.idJadwal == idJadwal) {
            return C;
        }
        C = C->next;
    }
    return NULL;
}

bool deleteChild(adrFilm P, string idJadwal) {
    adrJadwal C = P->firstChild;
    adrJadwal prev = NULL;
    while (C != NULL && C->info.idJadwal != idJadwal) {
        prev = C;
        C = C->next;
    }
    if (C == NULL) {
        return false;
    }
    if (prev == NULL) {
        P->firstChild = C->next;
    } else {
        prev->next = C->next;
    }
    delete C;
    return true;
}

void printChild(adrFilm P) {
    if (P->firstChild == NULL) {
        cout << "   (belum ada jadwal)" << endl;
        return;
    }
    adrJadwal C = P->firstChild;
    while (C != NULL) {
        cout << "   - [" << C->info.idJadwal << "] " << C->info.studio
             << " | " << C->info.jam << " | Rp" << C->info.harga << endl;
        C = C->next;
    }
}

void printAll(ListFilm L) {
    if (L.first == NULL) {
        cout << "List film kosong" << endl;
        return;
    }
    adrFilm P = L.first;
    while (P != NULL) {
        cout << "[" << P->info.idFilm << "] " << P->info.judul
             << " | " << P->info.genre << " | " << P->info.durasi << " menit" << endl;
        printChild(P);
        P = P->next;
    }
}

int hitungJadwal(adrFilm P) {
    int total = 0;
    adrJadwal C = P->firstChild;
    while (C != NULL) {
        total++;
        C = C->next;
    }
    return total;
}

adrJadwal cariJadwalTermurah(ListFilm L, adrFilm &filmPemilik) {
    adrJadwal termurah = NULL;
    filmPemilik = NULL;
    adrFilm P = L.first;
    while (P != NULL) {
        adrJadwal C = P->firstChild;
        while (C != NULL) {
            if (termurah == NULL || C->info.harga < termurah->info.harga) {
                termurah = C;
                filmPemilik = P;
            }
            C = C->next;
        }
        P = P->next;
    }
    return termurah;
}
