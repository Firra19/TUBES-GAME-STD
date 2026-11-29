#include "headerTubes.h"
#include <iostream>

using namespace std;

// SLL BAHAN
void createListBahan(ListBahan &L) {
    L.first = NULL;
}

void insertBahan(ListBahan &L, string nama, int harga) {
    ElmBahan* baru = new ElmBahan;
    baru->namaBahan = nama;
    baru->harga = harga;
    baru->next = NULL;

    if (L.first == NULL) {
        L.first = baru;
    } else {
        ElmBahan* temp = L.first;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = baru;
    }
}

void showBahan(ListBahan L) {
    ElmBahan* temp = L.first;
    int i = 1;
    cout << "--- RAK BAHAN (SLL) ---" << endl;
    while (temp != NULL) {
        cout << i << ". " << temp->namaBahan << " ($" << temp->harga << ")" << endl;
        temp = temp->next;
        i++;
    }
}

string getNamaBahanByIndex(ListBahan L, int index) {
    ElmBahan* temp = L.first;
    int i = 1;
    while (temp != NULL) {
        if (i == index) {
            return temp->namaBahan;
        }
        temp = temp->next;
        i++;
    }
    return "";
}

// DLL BUKU RESEP
void createListResep(ListResep &L) {
    L.first = NULL;
    L.last = NULL;
}

void insertResep(ListResep &L, string menu, string desc) {
    ElmResep* baru = new ElmResep;
    baru->namaMenu = menu;
    baru->deskripsi = desc;
    baru->next = NULL;
    baru->prev = NULL;

    if (L.first == NULL) {
        L.first = baru;
        L.last = baru;
    } else {
        baru->prev = L.last;
        L.last->next = baru;
        L.last = baru;
    }
}

void bukaBukuResep(ListResep L) {
    if (L.first == NULL) return;
    ElmResep* curr = L.first;
    char pilihan;
    do {
        cout << "===============================" << endl;
        cout << "BUKU RESEP (DLL)" << endl;
        cout << "Menu : " << curr->namaMenu << endl;
        cout << "Info : " << curr->deskripsi << endl;
        cout << "===============================" << endl;
        cout << "[N] Next | [P] Prev | [X] Tutup Buku : ";
        cin >> pilihan;

        if ((pilihan == 'N' || pilihan == 'n') && curr->next != NULL) {
            curr = curr->next;
        } else if ((pilihan == 'P' || pilihan == 'p') && curr->prev != NULL) {
            curr = curr->prev;
        }
    } while (pilihan != 'X' && pilihan != 'x');
}

// IMPLEMENTASI MLL PIZZA (4 KUADRAN)
void createPizzaKosong(ListPizza &P) {
    P.first = NULL;
    P.statusOven = "Mentah";
    P.jumlahPotong = 0;

    string posisi[4] = {"Kiri Atas", "Kanan Atas", "Kiri Bawah", "Kanan Bawah"};
    ElmKuadran* tail = NULL;

    for (int i = 0; i < 4; i++) {
        ElmKuadran* k = new ElmKuadran;
        k->nomorKuadran = i + 1;
        k->namaPosisi = posisi[i];
        k->firstTopping = NULL;
        k->next = NULL;

        if (P.first == NULL) {
            P.first = k;
            tail = k;
        } else {
            tail->next = k;
            tail = k;
        }
    }
}

void tambahToppingKeKuadran(ListPizza &P, int nomorKuadran, string namaTopping) {
    ElmKuadran* k = P.first;
    while (k != NULL) {
        if (nomorKuadran == 0 || k->nomorKuadran == nomorKuadran) {
            ElmTopping* tBaru = new ElmTopping;
            tBaru->namaTopping = namaTopping;
            tBaru->next = NULL;

            if (k->firstTopping == NULL) {
                k->firstTopping = tBaru;
            } else {
                ElmTopping* tempT = k->firstTopping;
                while (tempT->next != NULL) {
                    tempT = tempT->next;
                }
                tempT->next = tBaru;
            }
        }
        k = k->next;
    }
}

// Menghapus child topping terakhir
void hapusToppingTerakhir(ListPizza &P, int nomorKuadran) {
    ElmKuadran* k = P.first;
    while (k != NULL) {
        if (nomorKuadran == 0 || k->nomorKuadran == nomorKuadran) {
            if (k->firstTopping != NULL) {
                if (k->firstTopping->next == NULL) {
                    delete k->firstTopping;
                    k->firstTopping = NULL;
                } else {
                    ElmTopping* prev = NULL;
                    ElmTopping* curr = k->firstTopping;
                    while (curr->next != NULL) {
                        prev = curr;
                        curr = curr->next;
                    }
                    prev->next = NULL;
                    delete curr;
                }
            }
        }
        k = k->next;
    }
}

void tampilkanVisualPizza(ListPizza P) {
    cout << "-------------------------------------------------" << endl;
    cout << "| KONDISI PIZZA (Status: " << P.statusOven << " | Potong: " << P.jumlahPotong << ") |" << endl;
    cout << "-------------------------------------------------" << endl;
    ElmKuadran* k = P.first;
    while (k != NULL) {
        cout << "Kuadran " << k->nomorKuadran << " (" << k->namaPosisi << "): ";
        ElmTopping* t = k->firstTopping;
        if (t == NULL) {
            cout << "[Kosong]";
        }
        while (t != NULL) {
            cout << t->namaTopping;
            if (t->next != NULL) cout << ", ";
            t = t->next;
        }
        cout << endl;
        k = k->next;
    }
    cout << "-------------------------------------------------" << endl;
}

void resetPizza(ListPizza &P) {
    ElmKuadran* k = P.first;
    while (k != NULL) {
        ElmTopping* t = k->firstTopping;
        while (t != NULL) {
            ElmTopping* hapus = t;
            t = t->next;
            delete hapus;
        }
        k->firstTopping = NULL;
        k = k->next;
    }
    P.statusOven = "Mentah";
    P.jumlahPotong = 0;
}
//STACK

void createStackUndo(StackUndo &U) {
    U.top = NULL;
}

bool isStackUndoEmpty(StackUndo U) {
    return U.top == NULL;
}

void pushUndo(StackUndo &U, int kuadran, string namaTopping) {
    ElmUndo* baru = new ElmUndo;
    baru->nomorKuadran = kuadran;
    baru->namaTopping = namaTopping;
    baru->next = U.top;
    U.top = baru;
}

void popUndo(StackUndo &U, int &kuadran, string &namaTopping) {
    if (!isStackUndoEmpty(U)) {
        ElmUndo* hapus = U.top;
        kuadran = hapus->nomorKuadran;
        namaTopping = hapus->namaTopping;
        U.top = U.top->next;
        delete hapus;
    }
}

void clearStackUndo(StackUndo &U) {
    int k;
    string t;
    while (!isStackUndoEmpty(U)) {
        popUndo(U, k, t);
    }
}
// QUEUE PELANGGAN
void createQueue(QueuePelanggan &Q) {
    Q.head = NULL;
    Q.tail = NULL;
}

bool isQueueEmpty(QueuePelanggan Q) {
    return Q.head == NULL;
}

void enqueuePelanggan(QueuePelanggan &Q, string nama, string dialog, string topping, int kuadran, int potong) {
    ElmPelanggan* baru = new ElmPelanggan;
    baru->namaPelanggan = nama;
    baru->dialogPesanan = dialog;
    baru->targetTopping = topping;
    baru->targetKuadran = kuadran;
    baru->targetPotong = potong;
    baru->next = NULL;

    if (isQueueEmpty(Q)) {
        Q.head = baru;
        Q.tail = baru;
    } else {
        Q.tail->next = baru;
        Q.tail = baru;
    }
}

void dequeuePelanggan(QueuePelanggan &Q, ElmPelanggan &pelangganKeluar) {
    if (!isQueueEmpty(Q)) {
        ElmPelanggan* hapus = Q.head;
        pelangganKeluar = *hapus;
        Q.head = Q.head->next;
        if (Q.head == NULL) {
            Q.tail = NULL;
        }
        delete hapus;
    }
}

// STACK BOX
void createStack(StackBox &S) {
    S.top = NULL;
}

bool isStackEmpty(StackBox S) {
    return S.top == NULL;
}

void pushBox(StackBox &S, int nomor) {
    ElmBox* baru = new ElmBox;
    baru->nomorBox = nomor;
    baru->next = S.top;
    S.top = baru;
}

void popBox(StackBox &S, int &nomorBoxKeluar) {
    if (!isStackEmpty(S)) {
        ElmBox* hapus = S.top;
        nomorBoxKeluar = hapus->nomorBox;
        S.top = S.top->next;
        delete hapus;
    }
}

// LOADING BAR OVEN (<iostream> MURNI)
void jedaWaktu(int tingkatJeda) {
    for (volatile long i = 0; i < tingkatJeda * 40000000L; i++) {
    }
}

void animasiLoadingOven(int pilihanWaktu) {
    int batasBar;
    string labelAkhir;

    if (pilihanWaktu == 1) {
        batasBar = 8;
        labelAkhir = "Masih Mentah!";
    } else if (pilihanWaktu == 2) {
        batasBar = 15;
        labelAkhir = "Matang Sempurna!";
    } else {
        batasBar = 20;
        labelAkhir = "Gosong!";
    }

    cout << "\nMemanggang pizza di dalam oven..." << endl;
    for (int step = 0; step <= batasBar; step++) {

        cout << "\rOven: [";
        for (int i = 0; i < 20; i++) {
            if (i < step) cout << "#";
            else cout << "-";
        }
        int persen = (step * 100) / 20;
        cout << "] " << persen << "%   ";
        cout.flush();
        jedaWaktu(2);
    }
    cout << "-> " << labelAkhir << endl;
}


// EVALUASI PESANAN
int hitungSkorPesanan(ListPizza P, ElmPelanggan target) {
    int skor = 0;

    if (P.statusOven == "Matang") {
        skor += 30;
    } else {
        return 0;
    }

    if (P.jumlahPotong == target.targetPotong) {
        skor += 20;
    }

    bool toppingSesuai = false;
    ElmKuadran* k = P.first;
    while (k != NULL) {
        if (target.targetKuadran == 0 || k->nomorKuadran == target.targetKuadran) {
            ElmTopping* t = k->firstTopping;
            while (t != NULL) {
                if (t->namaTopping == target.targetTopping) {
                    toppingSesuai = true;
                }
                t = t->next;
            }
        }
        k = k->next;
    }

    if (toppingSesuai) {
        skor += 50;
    }

    return skor;
}




