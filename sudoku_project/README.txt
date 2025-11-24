Sudoku Generator Projesi

Bu proje, C dilinde yazilmis, rastgele, tek cozumlu 9x9 Sudoku bulmacalari ureten bir programdir.

Nasil Calisir:

1.  **Tam Cozumlu Sudoku Olusturma:** Backtracking (geri izleme) algoritmasi ile tam dolu bir Sudoku tablosu olusturulur. Sayilar rastgele secilir.
2.  **Bulmaca Olusturma:** Olusturulan tam cozumlu tablodan rastgele hucreler silinir. Her silme isleminden sonra, Sudoku'nun hala tek bir cozumu olup olmadigi kontrol edilir. Tek cozum garantisi icin 'Limit-2 cozum sayimi' yontemi kullanilir.

Algoritma:

*   **Backtracking:** Hem Sudoku uretimi hem de cozum sayimi icin kullanilir.
*   **Rastgelelik:** `rand()` fonksiyonu ile saglanir.

Kullanilan Fonksiyonlar:

*   `fill_board`: Tam cozumlu Sudoku tablosunu olusturur.
*   `remove_cells`: Tek cozumlu Sudoku bulmacasini olusturmak icin hucreleri siler.
*   `count_solutions`: Sudoku'nun kac cozumu oldugunu sayar ve tek cozum kontrolu yapar.
*   `is_safe` ve `is_safe_solver`: Sudoku kurallarina gore sayi yerlestirme kontrolu yapar.
*   `print_board`: Sudoku tablosunu ekrana basar.
