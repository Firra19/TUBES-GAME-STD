#include "headerTubes.h"

int main() {

    ListBahan rakBahan;
    ListResep bukuResep;
    ListPizza mejaPizza;
    QueuePelanggan antrean;
    StackBox tumpukanBox;
    StackUndo riwayatUndo;

    createListBahan(rakBahan);
    createListResep(bukuResep);
    createPizzaKosong(mejaPizza);
    createQueue(antrean);
    createStack(tumpukanBox);
    createStackUndo(riwayatUndo);

    insertBahan(rakBahan, "Saus Tomat", 2);
    insertBahan(rakBahan, "Keju Mozzarella", 3);
    insertBahan(rakBahan, "Pepperoni", 5);
    insertBahan(rakBahan, "Jamur", 4);

    insertResep(bukuResep, "Classic Pepperoni", "Saus, Keju, dan Pepperoni di semua kuadran (0). Panggang matang, potong 6.");
    insertResep(bukuResep, "Left-Side Mushroom", "Jamur khusus di Kuadran 1 (Kiri Atas) saja. Potong 4.");

    for (int i = 1; i <= 5; i++) {
        pushBox(tumpukanBox, i);
    }

    enqueuePelanggan(antrean, "Budi", "Halo! Saya pesan Pepperoni di semua bagian, potong 6 ya!", "Pepperoni", 0, 6);
    enqueuePelanggan(antrean, "Siti", "Kak, mau pizza pakai Jamur di bagian Kiri Atas (1) saja. Potong 4.", "Jamur", 1, 4);

    int totalUang = 0;

    cout << "=========================================" << endl;
    cout << "   GOOD PIZZA, GREAT PIZZA (CLI EDITION) " << endl;
    cout << "=========================================" << endl;

    while (!isQueueEmpty(antrean)) {
        ElmPelanggan pelangganSaatIni;
        dequeuePelanggan(antrean, pelangganSaatIni);
        resetPizza(mejaPizza);
        clearStackUndo(riwayatUndo);

        cout << "[PELANGGAN DATANG]: " << pelangganSaatIni.namaPelanggan << endl;
        cout << "Pesanan: \"" << pelangganSaatIni.dialogPesanan << "\"" << endl;

        bool selesaiMasak = false;
        while (!selesaiMasak) {
            cout << "--- MEJA DAPUR ---" << endl;
            cout << "1. Buka Buku Resep (DLL)" << endl;
            cout << "2. Tambah Topping ke Pizza (SLL -> MLL)" << endl;
            cout << "3. Undo Topping Terakhir (Pop Stack Undo)" << endl;
            cout << "4. Lihat Kondisi Pizza Saat Ini (MLL)" << endl;
            cout << "5. Lanjut ke Oven, Potong & Bungkus" << endl;
            cout << "Pilih aksi (1-5): ";
            int aksi;
            cin >> aksi;

            if (aksi == 1) {
                bukaBukuResep(bukuResep);
            } else if (aksi == 2) {
                showBahan(rakBahan);
                cout << "Pilih nomor bahan: ";
                int idxBahan;
                cin >> idxBahan;
                string namaBahan = getNamaBahanByIndex(rakBahan, idxBahan);

                if (namaBahan != "") {
                    cout << "Taruh di kuadran mana? (0: Semua, 1: Kiri Atas, 2: Kanan Atas, 3: Kiri Bawah, 4: Kanan Bawah): ";
                    int kuadran;
                    cin >> kuadran;

                    if (kuadran >= 0 && kuadran <= 4) {
                        tambahToppingKeKuadran(mejaPizza, kuadran, namaBahan);
                        pushUndo(riwayatUndo, kuadran, namaBahan);
                        cout << "-> " << namaBahan << " berhasil ditambahkan!" << endl;
                    } else {
                        cout << "-> Nomor kuadran tidak valid!" << endl;
                    }
                } else {
                    cout << "-> Bahan tidak valid!" << endl;
                }
            } else if (aksi == 3) {
                if (!isStackUndoEmpty(riwayatUndo)) {
                    int kuadranUndo;
                    string bahanUndo;
                    popUndo(riwayatUndo, kuadranUndo, bahanUndo);
                    hapusToppingTerakhir(mejaPizza, kuadranUndo);

                    if (kuadranUndo == 0) {
                        cout << "-> UNDO: " << bahanUndo << " dihapus dari semua kuadran!" << endl;
                    } else {
                        cout << "-> UNDO: " << bahanUndo << " dihapus dari Kuadran " << kuadranUndo << "!" << endl;
                    }
                } else {
                    cout << "-> Tidak ada gerakan topping yang bisa di-undo!" << endl;
                }
            } else if (aksi == 4) {
                tampilkanVisualPizza(mejaPizza);
            } else if (aksi == 5) {
                selesaiMasak = true;
            }
        }


        cout << "--- PROSES OVEN ---" << endl;
        cout << "Pilih waktu panggang (1: Sebentar/Mentah, 2: Pas/Matang, 3: Terlalu Lama/Gosong): ";
        int waktuOven;
        cin >> waktuOven;

        animasiLoadingOven(waktuOven);

        if (waktuOven == 1) mejaPizza.statusOven = "Mentah";
        else if (waktuOven == 2) mejaPizza.statusOven = "Matang";
        else mejaPizza.statusOven = "Gosong";


        cout << "--- PROSES CUTTING ---" << endl;
        cout << "Mau dipotong menjadi berapa bagian? (4 / 6 / 8): ";
        cin >> mejaPizza.jumlahPotong;

        cout << "--- PROSES BOXING (STACK) ---" << endl;
        if (isStackEmpty(tumpukanBox)) {
            cout << "Box habis! Mengisi ulang 3 box ke Stack..." << endl;
            for (int i = 1; i <= 3; i++) pushBox(tumpukanBox, i);
        }
        int boxTerpakai;
        popBox(tumpukanBox, boxTerpakai);
        cout << "Mengambil Box #" << boxTerpakai << " dari tumpukan teratas (Pop)." << endl;

        tampilkanVisualPizza(mejaPizza);
        int pendapatan = hitungSkorPesanan(mejaPizza, pelangganSaatIni);
        totalUang += pendapatan;

        cout << ">>> HASIL PENILAIAN " << pelangganSaatIni.namaPelanggan << " <<<" << endl;
        if (pendapatan == 100) {
            cout << "Sempurna! Pelanggan sangat puas! (+$100)" << endl;
        } else if (pendapatan > 0) {
            cout << "Lumayan, tapi ada yang kurang sesuai pesanan. (+$" << pendapatan << ")" << endl;
        } else {
            cout << "Pelanggan kecewa! Pizza mentah/gosong atau salah total. (+$0)" << endl;
        }
    }

    cout << "=========================================" << endl;
    cout << "TOKO TUTUP! Total Pendapatan Hari Ini: $" << totalUang << endl;
    cout << "=========================================" << endl;

    return 0;
}
