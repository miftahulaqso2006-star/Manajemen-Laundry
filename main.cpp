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
                cout << "Masukkan Nama         : ";
                cin >> nama;
                cout << "Masukkan No HP        : ";
                cin >> noHP;

                adrPelanggan p = createParent(id, nama, noHP);
                insertParent(L, p);

                cout << "Pelanggan berhasil ditambahkan!" << endl;
            }

        }else if (pilihan == 2){
            string id;

            cout << "\n--- HAPUS PELANGGAN ---" << endl;
            cout << "Masukkan ID Pelanggan: ";
            cin >> id;

            deleteParent(L, id);

        }else if (pilihan == 3){
            string id;

            cout << "\n--- CARI PELANGGAN ---" << endl;
            cout << "Masukkan ID Pelanggan: ";
            cin >> id;

            adrPelanggan p = findParent(L, id);

            if (p == nullptr){
                cout << "Pelanggan tidak ditemukan!" << endl;
            }else{
                cout << "\nData Pelanggan Ditemukan" << endl;
                cout << "ID Pelanggan : " << p->info.idPelanggan << endl;
                cout << "Nama         : " << p->info.nama << endl;
                cout << "No HP        : " << p->info.noHP << endl;
            }

        }else if (pilihan == 4){
            cout << "\n--- DAFTAR PELANGGAN ---" << endl;
            printParent(L);

        }else if (pilihan == 5){
            string idPelanggan;
            string idPesanan, jenis, layanan, masuk, selesai;
            float berat;

            cout << "\n--- TAMBAH PESANAN ---" << endl;
            cout << "Masukkan ID Pelanggan: ";
            cin >> idPelanggan;

            adrPelanggan p = findParent(L, idPelanggan);

            if (p == nullptr){
                cout << "Pelanggan tidak ditemukan!" << endl;
            }else{
                cout << "Masukkan ID Pesanan      : ";
                cin >> idPesanan;

                if (findChild(L, idPesanan) != nullptr){
                    cout << "ID pesanan sudah digunakan!" << endl;
                }else{
                    cout << "Masukkan Jenis Laundry   : ";
                    cin >> jenis;

                    cout << "Pilih Jenis Layanan" << endl;
                    cout << "1. Reguler" << endl;
                    cout << "2. Express" << endl;
                    cout << "Pilihan: ";

                    int pilihLayanan;
                    cin >> pilihLayanan;

                    if (pilihLayanan == 1){
                        layanan = "Reguler";
                    }else if (pilihLayanan == 2){
                        layanan = "Express";
                    }else{
                        layanan = "";
                        cout << "Pilihan layanan tidak valid!" << endl;
                    }

                    if (layanan != ""){
                        cout << "Masukkan Berat (kg)      : ";
                        cin >> berat;
                        cout << "Masukkan Tanggal Masuk   : ";
                        cin >> masuk;
                        cout << "Masukkan Tanggal Selesai : ";
                        cin >> selesai;

                        adrPesanan q = createChild(idPesanan, jenis, layanan, masuk, selesai, berat);
                        insertChild(p, q);

                        cout << "Pesanan berhasil ditambahkan!" << endl;
                    }
                }
            }

        }else if (pilihan == 6){
            string idPelanggan, idPesanan;

            cout << "\n--- HAPUS PESANAN ---" << endl;
            cout << "Masukkan ID Pelanggan: ";
            cin >> idPelanggan;

            adrPelanggan p = findParent(L, idPelanggan);

            if (p == nullptr){
                cout << "Pelanggan tidak ditemukan!" << endl;
            }else{
                cout << "Masukkan ID Pesanan: ";
                cin >> idPesanan;

                deleteChild(p, idPesanan);
            }

        }else if (pilihan == 7){
            string id;

            cout << "\n--- CARI PESANAN ---" << endl;
            cout << "Masukkan ID Pesanan: ";
            cin >> id;

            adrPesanan q = findChild(L, id);

            if (q == nullptr){
                cout << "Pesanan tidak ditemukan!" << endl;
            }else{
                cout << "\nData Pesanan Ditemukan" << endl;
                cout << "ID Pesanan      : " << q->info.idPesanan << endl;
                cout << "Jenis Laundry   : " << q->info.jenisLaundry << endl;
                cout << "Jenis Layanan   : " << q->info.jenisLayanan << endl;
                cout << "Berat           : " << q->info.berat << " kg" << endl;
                cout << "Tanggal Masuk   : " << q->info.tanggalMasuk << endl;
                cout << "Tanggal Selesai : " << q->info.tanggalSelesai << endl;
                cout << "Total Biaya     : Rp" << q->info.biaya << endl;
                cout << "Status          : " << q->info.status << endl;
            }

        }else if (pilihan == 8){
            string id;

            cout << "\n--- CARI PESANAN ---" << endl;
            cout << "Masukkan ID Pelanggan: ";
            cin >> id;

            adrPelanggan p = findParent(L, id);

            if (p == nullptr){
                cout << "Pelanggan tidak ditemukan!" << endl;
            }else{
                cout << "\nNama Pelanggan :" << p->info.nama << endl;
                printChild(p);
            }

        }else if (pilihan == 9){
            cout << "\n--- Rekap Biaya Laundry ---" << endl;
            rekapBiaya(L);

        }else if (pilihan == 10){
            cout << "\n--- Ubah Status Pesanan ---" << endl;
            updateStatus(L);

        }else if (pilihan == 11){
            cout << "\n--- Laporan Pesanan ---" << endl;
            laporanPesanan(L);

        }else if (pilihan == 0){
            cout << "\n--- Terima kasih telah menggunakan program!" << endl;

        }else{
            cout << "\n--- Pilihann tidak valid! ---" << endl;

        }
    }
}
