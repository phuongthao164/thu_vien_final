#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>
#include "sach.h"

// Khai báo giá trị mặc định
#define MAX_LEN 200
#define MAX_SACH 500

 // Khai báo danh sách các loại sách
struct DS_Sach ds_sach = {0};

//============================================================================================

// ========== CÁC HÀM BỔ SUNG CHO HÀM CHÍNH ==========
// 1. Hàm xóa newline sau khi gọi fgets
extern void strip_newline(char *s);

// 2. Hàm xóa bộ nhớ đệm
extern void remove_buffer();

// 3. Hàm bổ sung chức năng chọn option menu quản lý
extern int read_int_safe(const char *prompt, int *out);

// 4. Hàm lưu danh sách các loại sách vào file
void luu_danh_sach_sach(const char *file_sach) {
    FILE *file = fopen(file_sach, "w");
    if (file == NULL) {
        printf("Lỗi khi mở file để ghi.\n");
        return;
    }

    fprintf(file, "Mã sách|Tên sách|Tác giả|NXB|Năm xuất bản|Thể loại|Giá sách|Số quyển sách|Số quyển sách gốc\n");

    for (int i = 0; i < ds_sach.tong_so_sach; i++) {
        struct Sach *sach = &ds_sach.sach[i];
        fprintf(file,
            "%s|%s|%s|%s|%d|%s|%.0f|%d|%d\n",
            sach->isbn,
            sach->ten_sach,
            sach->tac_gia,
            sach->nha_xuat_ban,
            sach->nam_xuat_ban,
            sach->the_loai,
            sach->gia_sach,
            sach->so_quyen,
            sach->tong_so_quyen_goc
        );
    }

    fclose(file);
}

// 5. Hàm đọc danh sách các loại sách từ file
void doc_danh_sach_sach(const char *file_sach) {
    FILE *file = fopen(file_sach, "r");
    if (file == NULL) {
        printf("Lỗi khi mở file để đọc.\n");
        return;
    }
    ds_sach.tong_so_sach = 0;

    char buffer[512];
    fgets(buffer, sizeof(buffer), file);

    while (fgets(buffer, sizeof(buffer), file)) {
        strip_newline(buffer);
        if (strlen(buffer) == 0) continue;

        struct Sach *sach = &ds_sach.sach[ds_sach.tong_so_sach];
        char *token = strtok(buffer, "|");
        if (!token) continue;
        strcpy(sach->isbn, token);

        token = strtok(NULL, "|");
        strcpy(sach->ten_sach, token ? token : "");

        token = strtok(NULL, "|");
        strcpy(sach->tac_gia, token ? token : "");

        token = strtok(NULL, "|");
        strcpy(sach->nha_xuat_ban, token ? token : "");

        token = strtok(NULL, "|");
        sach->nam_xuat_ban = atoi(token);

        token = strtok(NULL, "|");
        strcpy(sach->the_loai, token ? token : "");

        token = strtok(NULL, "|");
        sach->gia_sach = atof(token);

        token = strtok(NULL, "|");
        sach->so_quyen = atoi(token);

        token = strtok(NULL, "|");
        sach->tong_so_quyen_goc = atoi(token);

        ds_sach.tong_so_sach++;
    }

    fclose(file);
}

// 6. Hàm tìm kiếm theo ISBN
int find_index_by_isbn(char *isbn_sach) {
    for (int i = 0; i < ds_sach.tong_so_sach; i++) {
        if (strcmp(ds_sach.sach[i].isbn, isbn_sach) == 0) return i;
    }
    return -1;
}

// 7. Hàm in thông tin sách
void in_thong_tin_sach(struct Sach *sach) {
        printf("\n  *Loại sách có ISBN: %s\n", sach->isbn);
        printf("  Tên sách: %s\n",            sach->ten_sach);
        printf("  Tác giả: %s\n",             sach->tac_gia);
        printf("  NXB: %s\n",                 sach->nha_xuat_ban);
        printf("  Năm xuất bản: %d\n",        sach->nam_xuat_ban);
        printf("  Thể loại: %s\n",            sach->the_loai);
        printf("  Giá sách: %.0f đồng\n",     sach->gia_sach);
        printf("  Số quyển sách: %d quyển\n", sach->so_quyen);
}

//============================================================================================

// ========== CÁC HÀM CHÍNH ==========
// 2b. Hàm thêm sách
void them_sach() {
    if (ds_sach.tong_so_sach >= MAX_SACH) {
        printf("  Đã đạt số lượng sách tối đa (%d).\n", MAX_SACH);
        return;
    }
    printf("\n  -- Vui lòng nhập thông tin sách mới: \n");

    struct Sach *sach = &ds_sach.sach[ds_sach.tong_so_sach];
    char buf[64];

    // ISBN
    printf("  Nhập mã sách (vd: MS_001): ");
    fgets(sach->isbn, sizeof(sach->isbn), stdin);
    strip_newline(sach->isbn);

    // Tên sách
    printf("  Nhập tên sách: ");
    fgets(sach->ten_sach, sizeof(sach->ten_sach), stdin);
    strip_newline(sach->ten_sach);

    // Tác giả
    printf("  Nhập tác giả: ");
    fgets(sach->tac_gia, sizeof(sach->tac_gia), stdin);
    strip_newline(sach->tac_gia);

    // Nhà xuất bản
    printf("  Nhập nhà xuất bản: ");
    fgets(sach->nha_xuat_ban, sizeof(sach->nha_xuat_ban), stdin);
    strip_newline(sach->nha_xuat_ban);

    // Năm xuất bản
    printf("  Nhập năm xuất bản: ");
    fgets(buf, sizeof(buf), stdin);
    sach->nam_xuat_ban = atoi(buf);

    // Thể loại
    printf("  Nhập thể loại: ");
    fgets(sach->the_loai, sizeof(sach->the_loai), stdin);
    strip_newline(sach->the_loai);

    // Giá sách
    printf("  Nhập giá sách (vd: 150000): ");
    fgets(buf, sizeof(buf), stdin);
    sach->gia_sach = atof(buf);

    // Số quyển
    printf("  Nhập số quyển sách: ");
    fgets(buf, sizeof(buf), stdin);
    sach->so_quyen = atoi(buf);

    sach->tong_so_quyen_goc = sach->so_quyen;
    ds_sach.tong_so_sach++;

    printf(">> Thêm sách thành công!\n");
    luu_danh_sach_sach("danh_sach_sach.txt");
    remove_buffer();
}
    
// 2a.Hàm hiển thị danh sách các loại sách
void danh_sach_sach() {
    doc_danh_sach_sach("danh_sach_sach.txt");
    if (ds_sach.tong_so_sach == 0) {
        printf("  >> Không có sách trong thư viện.\n");
        return;
    }

    printf("\n=== Danh sách sách ===\n");
    printf("\n  Số sách hiện tại trong thư viện có: %d loại.\n",ds_sach.tong_so_sach);
    printf("=== Danh sách các loại sách trong thư viện ===");

    for (int i = 0; i < ds_sach.tong_so_sach; i++) {
        struct Sach *sach = &ds_sach.sach[i];
        printf("\n  *Loại sách thứ %d (ISBN: %s)\n", i+1, sach->isbn);
        printf("  Tên sách: %s\n",            sach->ten_sach);
        printf("  Tác giả: %s\n",             sach->tac_gia);
        printf("  NXB: %s\n",                 sach->nha_xuat_ban);
        printf("  Năm xuất bản: %d\n",        sach->nam_xuat_ban);
        printf("  Thể loại: %s\n",            sach->the_loai);
        printf("  Giá sách: %.0f đồng\n",     sach->gia_sach);
        printf("  Số quyển sách: %d quyển\n", sach->so_quyen);
    }
    remove_buffer();
}

// 2c. Hàm chỉnh sửa thông tin sách
void chinh_sua_sach(char *isbn_sach) {
    doc_danh_sach_sach("danh_sach_sach.txt");

    int found = 0;
    for (int i = 0; i < ds_sach.tong_so_sach; i++) {
        struct Sach *sach = &ds_sach.sach[i];

        if (strcmp(ds_sach.sach[i].isbn, isbn_sach) == 0) {  
            found = 1;        
            printf("  == Chỉnh sửa thông tin sách có mã: %s \n",isbn_sach);
            printf ("  Thông tin hiện tại là:\n");
            printf("  Tên sách: %s\n",            sach->ten_sach);
            printf("  Tác giả: %s\n",             sach->tac_gia);
            printf("  NXB: %s\n",                 sach->nha_xuat_ban);
            printf("  Năm xuất bản: %d\n",        sach->nam_xuat_ban);
            printf("  Thể loại: %s\n",            sach->the_loai);
            printf("  Giá sách: %.0f đồng\n",     sach->gia_sach);
            printf("  Số quyển sách: %d quyển\n", sach->so_quyen);    

            printf("  Nhập thông tin muốn chỉnh sửa:\n");
            char buffer[MAX_LEN];

            // Tên sách
            printf("\nNhập tên sách mới (Nhấn ENTER để giữ nguyên): ");
            fgets(buffer, sizeof(buffer), stdin);
            strip_newline(buffer);
            if (strlen(buffer) > 0)
                strcpy(sach->ten_sach, buffer);

            // Tác giả
            printf("\nNhập tác giả mới (Nhấn ENTER để giữ nguyên): ");
            fgets(buffer, sizeof(buffer), stdin);
            strip_newline(buffer);
            if (strlen(buffer) > 0)
                strcpy(sach->tac_gia, buffer);            

            // NXB
            printf("\nNhập NXB mới (Nhấn ENTER để giữ nguyên): ");
            fgets(buffer, sizeof(buffer), stdin);
            strip_newline(buffer);
            if (strlen(buffer) > 0)
                strcpy(sach->nha_xuat_ban, buffer); 

            // Năm xuất bản
            printf("\nNhập năm xuất bản mới (Nhấn ENTER để giữ nguyên): ");
            fgets(buffer, sizeof(buffer), stdin);
            strip_newline(buffer);
            if (strlen(buffer) > 0)
                sach->nam_xuat_ban = atoi(buffer);

            // Thể loại
            printf("\nNhập thể loại mới (Nhấn ENTER để giữ nguyên): ");
            fgets(buffer, sizeof(buffer), stdin);
            strip_newline(buffer);
            if (strlen(buffer) > 0)
                strcpy(sach->the_loai, buffer);

            // Giá sách
            printf("\nNhập giá sách mới (Nhấn ENTER để giữ nguyên): ");
            fgets(buffer, sizeof(buffer), stdin);
            strip_newline(buffer);
            if (strlen(buffer) > 0)
                sach->gia_sach = atof(buffer);

            // Số quyển sách
            printf("\nNhập số quyển sách mới (Nhấn ENTER để giữ nguyên): ");
            fgets(buffer, sizeof(buffer), stdin);
            strip_newline(buffer);
            if (strlen(buffer) > 0) {
                sach->so_quyen = atoi(buffer);
                sach->tong_so_quyen_goc = sach->so_quyen;
            }
            printf("-> Thông tin sách đã được cập nhật!\n");           
            luu_danh_sach_sach("danh_sach_sach.txt");
            return;
            }
        }
    if (!found) {
        printf("-> Không tìm thấy loại sách nào có mã %s.\n", isbn_sach);
    }
    remove_buffer();
}

// 2d. Hàm xóa thông tin sách
void xoa_sach(const char *isbn_sach) {
    doc_danh_sach_sach("danh_sach_sach.txt");

    int idx = find_index_by_isbn((char*)isbn_sach);
    if (idx == -1) {
        printf(">> Không tìm thấy sách có ISBN: %s\n", isbn_sach);
        return;
    }

    for (int j = idx; j < ds_sach.tong_so_sach - 1; j++) {
        ds_sach.sach[j] = ds_sach.sach[j + 1]; 
    }
    ds_sach.tong_so_sach--;

    printf(">> Đã xóa sách có ISBN: %s\n", isbn_sach);
    FILE *file = fopen("danh_sach_sach.txt", "w");
    if (!file) {
        printf("Lỗi: Không mở được file để ghi.\n");
        return;
    }

    fprintf(file, "Mã sách|Tên sách|Tác giả|NXB|Năm xuất bản|Thể loại|Giá sách|Số quyển sách|Số quyển sách gốc\n");

    for (int i = 0; i < ds_sach.tong_so_sach; i++) {
        struct Sach *s = &ds_sach.sach[i];
        fprintf(file,
                "%s|%s|%s|%s|%d|%s|%.0f|%d|%d\n",
                s->isbn,
                s->ten_sach,
                s->tac_gia,
                s->nha_xuat_ban,
                s->nam_xuat_ban,
                s->the_loai,
                s->gia_sach,
                s->so_quyen,
                s->tong_so_quyen_goc
        );
    }

    fclose(file);
}

// 2e. Hàm tìm kiếm sách theo ISBN
void tim_kiem_theo_isbn(char *isbn_sach) {
    doc_danh_sach_sach("danh_sach_sach.txt");
    int found = 0;

    for (int i = 0; i < ds_sach.tong_so_sach; i++) {
        struct Sach *sach = &ds_sach.sach[i];
        if (strcmp(isbn_sach, sach->isbn) == 0) {
            printf("\n=== TÌM THẤY SÁCH ===\n");
            in_thong_tin_sach(sach);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("-> Không tìm thấy sách có ISBN: %s\n", isbn_sach);
    }
    remove_buffer();
}

// 2f. Hàm tìm kiếm sách theo tên sách
void tim_kiem_theo_ten_sach(char *ten_can_tim) {
    doc_danh_sach_sach("danh_sach_sach.txt");
    int found = 0;

    for (int i = 0; i < ds_sach.tong_so_sach; i++) {
        struct Sach *sach = &ds_sach.sach[i];

        if (strstr(sach->ten_sach, ten_can_tim) != NULL) {
            printf("\n=== TÌM THẤY SÁCH ===\n");
            in_thong_tin_sach(sach);
            found = 1;
        }        
    }
    if (!found) {
        printf("-> Không tìm thấy sách nào có tên: %s \n", ten_can_tim);
    }
    remove_buffer();
}

// 2. Hàm menu quản lý sách
void quan_ly_sach() {
    int chon;
    char isbn_sach[100];
    char ten_can_tim[100];
    printf("\n===== MENU SÁCH =====\n");
    printf("\n1. Xem danh sách sách\n");
    printf("2. Thêm sách\n");
    printf("3. Chỉnh sửa thông tin sách\n");
    printf("4. Xóa sách\n");
    printf("5. Tìm kiếm sách theo ISBN\n");
    printf("6. Tìm kiếm sách theo tên sách\n");
    printf("0. Quay lại\n");
    
    if (!read_int_safe("Chọn chức năng: ", &chon)) {
        printf("  -> Nhập không hợp lệ!\n");
        return;
    }
    
    switch(chon) {
        case 1:
            danh_sach_sach();
            break;
        case 2:
            them_sach(); // Hàm thêm sách
            break;
        case 3:
            printf("\n  Nhập Mã sách ISBN muốn chỉnh sửa: ");
            fgets(isbn_sach,sizeof(isbn_sach),stdin);
            strip_newline(isbn_sach);
            chinh_sua_sach(isbn_sach); // Hàm chỉnh sửa thông tin sách
            break;
        case 4:
            printf("\n  Nhập Mã sách ISBN muốn xóa: ");
            fgets(isbn_sach,sizeof(isbn_sach),stdin);
            strip_newline(isbn_sach);
            xoa_sach(isbn_sach);   // Hàm xóa thông tin sách
            break;  
        case 5:
            printf("\n  Nhập Mã sách ISBN cần tìm: ");
            fgets(isbn_sach,sizeof(isbn_sach),stdin);
            strip_newline(isbn_sach);
            tim_kiem_theo_isbn(isbn_sach);   // Hàm tìm kiếm sách theo ISBN
            break;
        case 6:
            printf("\n  Nhập tên sách cần tìm: ");
            fgets(ten_can_tim,sizeof(ten_can_tim),stdin);
            strip_newline(ten_can_tim);
            tim_kiem_theo_ten_sach(ten_can_tim);   // Hàm tìm kiếm sách theo tên 
            break;
        case 0:
            return;
        default:
            printf(">> Chọn không hợp lệ. Thử lại nhé!\n");
    }
}
