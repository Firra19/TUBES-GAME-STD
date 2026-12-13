#ifndef HEADERTUBES_H_INCLUDED
#define HEADERTUBES_H_INCLUDED

#include <iostream>
using namespace std;

// 1. SINGLE LINKED LIST (Rak Bahan)
struct ElmBahan {
    string namaBahan;
    int harga;
    ElmBahan* next;
};

struct ListBahan {
    ElmBahan* first;
};

// 2. DOUBLE LINKED LIST (Buku Resep)
struct ElmResep {
    string namaMenu;
    string deskripsi;
    ElmResep* next;
    ElmResep* prev;
};

struct ListResep {
    ElmResep* first;
    ElmResep* last;
};

// 3. MULTI LINKED LIST (Pizza & 4 Kuadran)
struct ElmTopping {
    string namaTopping;
    ElmTopping* next;
};

struct ElmKuadran {
    int nomorKuadran;
    string namaPosisi;
    ElmTopping* firstTopping;
    ElmKuadran* next;
};

struct ListPizza {
    ElmKuadran* first;
    string statusOven;
    int jumlahPotong;
};

// 4. QUEUE (Antrean Pelanggan)
struct ElmPelanggan {
    string namaPelanggan;
    string dialogPesanan;
    string targetTopping;
    int targetKuadran;
    int targetPotong;
    ElmPelanggan* next;
};

struct QueuePelanggan {
    ElmPelanggan* head;
    ElmPelanggan* tail;
};

// 5. STACK (Tumpukan Box & Stack Undo Topping)
struct ElmBox {
    int nomorBox;
    ElmBox* next;
};

struct StackBox {
    ElmBox* top;
};

struct ElmUndo {
    int nomorKuadran;
    string namaTopping;
    ElmUndo* next;
};

struct StackUndo {
    ElmUndo* top;
};

//SLL Bahan
void createListBahan(ListBahan &L);
void insertBahan(ListBahan &L, string nama, int harga);
void showBahan(ListBahan L);
string getNamaBahanByIndex(ListBahan L, int index);

//DLL Resep
void createListResep(ListResep &L);
void insertResep(ListResep &L, string menu, string desc);
void bukaBukuResep(ListResep L);

//MLL Pizza
void createPizzaKosong(ListPizza &P);
void tambahToppingKeKuadran(ListPizza &P, int nomorKuadran, string namaTopping);
void hapusToppingTerakhir(ListPizza &P, int nomorKuadran);
void tampilkanVisualPizza(ListPizza P);
void resetPizza(ListPizza &P);

//Stack Undo Topping
void createStackUndo(StackUndo &U);
bool isStackUndoEmpty(StackUndo U);
void pushUndo(StackUndo &U, int kuadran, string namaTopping);
void popUndo(StackUndo &U, int &kuadran, string &namaTopping);
void clearStackUndo(StackUndo &U);

//Queue Pelanggan
void createQueue(QueuePelanggan &Q);
bool isQueueEmpty(QueuePelanggan Q);
void enqueuePelanggan(QueuePelanggan &Q, string nama, string dialog, string topping, int kuadran, int potong);
void dequeuePelanggan(QueuePelanggan &Q, ElmPelanggan &pelangganKeluar);

//Stack Box
void createStack(StackBox &S);
bool isStackEmpty(StackBox S);
void pushBox(StackBox &S, int nomor);
void popBox(StackBox &S, int &nomorBoxKeluar);

void jedaWaktu(int tingkatJeda);
void animasiLoadingOven(int pilihanWaktu);
int hitungSkorPesanan(ListPizza P, ElmPelanggan target);



#endif // HEADERTUBES_H_INCLUDED
