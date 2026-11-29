# Wong-Jowo
# Tugas Besar Struktur Data — Topik 13: Les Privat Tutor dan Murid

**Kelas:** IF-49-REG11 · Semester Ganjil 2026/2027
**Model MLL:** MLL-02 (relasi M-N, list parent, child, dan relasi terpisah)
**Anggota kelompok:**
1. <Nama> — <NIM>
2. <Nama> — <NIM>
3. <Nama> — <NIM>

## Deskripsi
Program console untuk mencatat les privat antara tutor dan murid. Satu tutor
dapat mengajar banyak murid, dan satu murid dapat belajar dengan banyak tutor.
Setiap sesi les dicatat sebagai relasi yang menyimpan tanggal, jam mulai, durasi,
dan catatan perkembangan.

## Struktur Data

| Komponen | Isi | Keterangan |
|---|---|---|
| Parent (ListTutor) | ID, nama, mapel, tarif/jam | Disisipkan di awal (insert first) |
| Child (ListMurid) | ID, nama, jenjang, alamat | Disisipkan di akhir (insert last) |
| Relasi (ListSesi) | tanggal, jam mulai, durasi, mapel, catatan + pointer tutor & murid | Disisipkan di akhir |
| BST | key = tarif per jam, berisi pointer ke elemen tutor | Dipakai untuk pencarian rentang tarif |

Diagram:
