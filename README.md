# Travel Agency and Tourist Destination Management System
Program C++ untuk mengelola data paket wisata dan destinasi menggunakan Multi Linked List dan Binary Search Tree.

## Latar Belakang
Biro perjalanan wisata mengelola data paket wisata dan destinasi yang jumlahnya terus bertambah dan saling berkaitan. Sebuah paket umumnya mencakup lebih dari satu destinasi, sedangkan sebuah destinasi dapat muncul pada banyak paket. Hubungan many-to-many ini membutuhkan representasi khusus agar keterkaitan antardata tetap terjaga, tidak redundan, dan mudah ditelusuri. <br> <br>
Proyek ini menerapkan Multi Linked List untuk merepresentasikan hubungan tersebut dan Binary Search Tree untuk mendukung pencarian serta pengurutan data. Data disimpan satu kali di dalam list, sedangkan relasi dan BST hanya merujuknya melalui pointer.

## Struktur Data
<table>
  <tr>
    <td>Struktur</td>
    <td>Entitas</td>
    <td>Jenis</td>
    <td>Metode Insert</td>
  </tr>
  <tr>
    <td>List Parent</td>
    <td>Paket Wisata</td>
    <td>Doubly Linked List (DLL)</td>
    <td>Insert Last</td>
  </tr>
  <tr>
    <td>List Child</td>
    <td>Destinasi</td>
    <td>Singly Linked List (SLL)</td>
    <td>Insert First</td>
  </tr>
  <tr>
    <td>List Relasi</td>
    <td>Paket dan Destinasi</td>
    <td>Singly Linked List</td>
    <td>Insert First</td>
  </tr>
  <tr>
    <td>BST Destinasi</td>
    <td>Destinasi</td>
    <td>Binary Search Tree, key <code>idDestinasi</code></td>
    <td>-</td>
  </tr>
  <tr>
    <td>BST Paket</td>
    <td>Paket Wisata</td>
    <td>Binary Search Tree, key <code>harga</code></td>
    <td>-</td>
  </tr>
</table>
