#include <iostream>
#include "Tubes.h"

using namespace std;

int main(){
    ListPelanggan L;
    string pilihan;
    string id, nama, noHP;
    string idPesanan, layanan, paket;
    string masuk, selesai;
    string pilLayanan, pilPaket;
    adrPelanggan p;
    adrPesanan q;
    float berat;

    createList(L);
    insertDataPelanggan(L);

    while (pilihan != "0"){
        cout << "\n==================================" << endl;
        cout << "     PROGRAM MANAJEMEN LAUNDRY    " << endl;
        cout << "==================================" << endl;
        cout << "1. Tambah Pelanggan" << endl;
        cout << "2. Hapus Pelanggan" << endl;
        cout << "3. Cari Pelanggan" << endl;
        cout << "4. Tampilkan Semua Pelanggan" << endl;
        cout << "5. Tambah Pesanan" << endl;
        cout << "6. Hapus Pesanan" << endl;
        cout << "7. Cari Pesanan" << endl;
        cout << "8. Tampilkan Pesanan Pelanggan" << endl;
        cout << "9. Rekap Biaya Laundry" << endl;
        cout << "10. Ubah Status Pesanan" << endl;
        cout << "11. Laporan Pesanan" << endl;
        cout << "12. Tampilkan Semua Pesanan" << endl;
        cout << "0. Keluar" << endl;
        cout << "==================================" << endl;
        pilihan = inputAngka("Pilih menu; ");

        if (pilihan == "1"){
            cout << "\n--- TAMBAH PELANGGAN ---" << endl;
            id = inputAngka("Masukkan ID Pelanggan : ");
            
            if (findParent(L, id) != nullptr){
                cout << "ID pelanggan sudah digunakan!" << endl;
            }else{
                nama = inputHuruf("Masukkan Nama         : ");
                noHP = inputAngka("Masukkan No HP        : ");

                p = createParent(id, nama, noHP);
                insertParent(L, p);

                cout << "Pelanggan berhasil ditambahkan!" << endl;
            }

        }else if (pilihan == "2"){
            cout << "\n--- HAPUS PELANGGAN ---" << endl;
            id = inputAngka("Masukkan ID Pelanggan: ");
            deleteParent(L, id);

        }else if (pilihan == "3"){
            cout << "\n--- CARI PELANGGAN ---" << endl;
            id = inputAngka("Masukkan ID Pelanggan: ");
            p = findParent(L, id);

            if (p == nullptr){
                cout << "Pelanggan tidak ditemukan!" << endl;
            }else{
                cout << "\nData Pelanggan Ditemukan" << endl;
                cout << "ID Pelanggan : " << p->info.idPelanggan << endl;
                cout << "Nama         : " << p->info.nama << endl;
                cout << "No HP        : " << p->info.noHP << endl;
            }

        }else if (pilihan == "4"){
            cout << "\n--- DAFTAR PELANGGAN ---" << endl;
            printParent(L);

        }else if (pilihan == "5"){
            cout << "\n--- TAMBAH PESANAN ---" << endl;
            id = inputAngka("Masukkan ID Pelanggan: ");
            p = findParent(L, id);

            if (p != nullptr){
                idPesanan = inputAngka("Masukkan ID Pesanan: ");

                if (findChild(L, idPesanan) == nullptr){
                    cout << "\nPilih Jenis Layanan:" << endl;
                    cout << "1. Cuci" << endl;
                    cout << "2. Setrika" << endl;
                    cout << "3. Cuci+Setrika" << endl;

                    pilLayanan = inputAngka("Pilihan: ");

                    while (pilLayanan != "1" && pilLayanan != "2" && pilLayanan != "3"){
                        cout << "Pilihan tidak valid!" << endl;
                        pilLayanan = inputAngka("Pilihan ulang: ");
                    }
                    if (pilLayanan == "1"){
                        layanan = "Cuci";
                    }else if (pilLayanan == "2"){
                        layanan = "Setrika";
                    }else{
                        layanan = "Cuci+Setrika";
                    }
                    
                    cout << "\nPilih Paket Kecepatan:" << endl;
                    cout << "1. Reguler" << endl;
                    cout << "2. Express" << endl;
                    pilPaket = inputAngka("Pilihan: ");

                    while (pilPaket != "1" && pilPaket != "2"){
                        cout << "Pilihan tidak valid!" << endl;
                        pilPaket = inputAngka("Pilihan ulang: ");
                    }

                    if (pilPaket == "1"){
                        paket = "Reguler";
                    }else{
                        paket = "Express";
                    }

                    cout << "Masukkan Tanggal Masuk: ";
                    cin >> masuk;

                    cout << "Masukkan Tanggal Selesai: ";
                    cin >> selesai;

                    cout << "Masukkan Berat (kg): ";
                    cin >> berat;

                    q = createChild(idPesanan, paket, layanan, masuk, selesai, berat);

                    insertChild(p, q);

                    cout << "Pesanan berhasil ditambahkan!" << endl;
                }else{
                    cout << "ID Pesanan sudah digunakan!" << endl;
                }
            }else{
                cout << "Pelanggan tidak ditemukan!" << endl;
            }

        }else if (pilihan == "6"){
            cout << "\n--- HAPUS PESANAN ---" << endl;
            id = inputAngka("Masukkan ID Pelanggan: ");
            p = findParent(L, id);

            if (p == nullptr){
                cout << "Pelanggan tidak ditemukan!" << endl;
            }else{
                printChild(p);
                idPesanan = inputAngka("Masukkan ID Pesanan: ");
                deleteChild(p, idPesanan);
            }

        }else if (pilihan == "7"){

            cout << "\n--- CARI PESANAN ---" << endl;
            idPesanan = inputAngka("Masukkan ID Pesanan: ");
            q = findChild(L, idPesanan);

            if (q == nullptr){
                cout << "Pesanan tidak ditemukan!" << endl;
            }else{
                cout << "\nData Pesanan Ditemukan" << endl;
                cout << "ID Pesanan        : " << q->info.idPesanan << endl;
                cout << "Jenis Layanan     : " << q->info.jenisLayanan << endl;
                cout << "Paket Kecepatan   : " << q->info.paketKecepatan << endl;
                cout << "Berat             : " << q->info.berat << " kg" << endl;
                cout << "Tanggal Masuk     : " << q->info.tanggalMasuk << endl;
                cout << "Tanggal Selesai   : " << q->info.tanggalSelesai << endl;
                cout << "Total Biaya       : Rp" << q->info.biaya << endl;
                cout << "Status            : " << q->info.status << endl;
            }

        }else if (pilihan == "8"){
            cout << "\n--- TAMPILKAN PESANAN PELANGGAN ---" << endl;
            id = inputAngka("Masukkan ID Pelanggan: ");
            p = findParent(L, id);

            if (p == nullptr){
                cout << "Pelanggan tidak ditemukan!" << endl;
            }else{
                cout << "Nama Pelanggan :" << p->info.nama << endl;
                printChild(p);
            }

        }else if (pilihan == "9"){
            cout << "\n--- REKAP BIAYA LAUNDRY ---" << endl;
            rekapBiaya(L);

        }else if (pilihan == "10"){
            cout << "\n--- UBAH STATUS PESANAN ---" << endl;
            updateStatus(L);

        }else if (pilihan == "11"){
            cout << "\n--- LAPORAN PESANAN ---" << endl;
            laporanPesanan(L);

        }else if (pilihan == "12"){
            cout << "\n--- TAMPILKAN SEMUA DATA ---" << endl;
            printAll(L);

        }else if (pilihan == "0"){
            cout << "\n--- Terima kasih telah menggunakan program!" << endl;

        }else{
            cout << "\n--- Pilihann tidak valid! ---" << endl;

        }
    }
}
