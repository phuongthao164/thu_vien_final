#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>
#include "sach.h"     
#include "doc_gia.h" 
#include "phieu_muon_tra.h"

// Khai báo giá trị mặc định
#define MAX_LEN           100
#define MAX_PHIEU         200
#define MAX_SACH_MUON     10
#define NGAY_MUON_TOI_DA  7
#define PHI_PHAT_MOI_NGAY 5000LL

 // Phiếu mượn sách
struct DS_PhieuMuonTra ds_phieu = {0};

// Sách
extern struct DS_Sach ds_sach;

// Độc giả
extern struct DS_DocGia ds_doc_gia;

//============================================================================================

// ========== CÁC HÀM BỔ SUNG CHO HÀM CHÍNH ==========
// 1. Hàm xóa newline sau khi gọi fgets
extern void strip_newline(char *str);

// 2. Hàm bổ sung chức năng chọn option menu quản lý
extern int read_int_safe(const char *prompt, int *out);

// 3. Hàm xóa bộ nhớ đệm
extern void remove_buffer();

// 4. Hàm tính số ngày trong mỗi tháng
int ngay_trong_thang(int month, int year) {
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (month == 2 && nam_nhuan(year)) return 29;
    return days[month-1];
}

// 5. Hàm chuyển dạng "dd/mm/yyyy" sang tổng số ngày
long convert_to_days(const char *date_str) {
    int d, m, y;
    sscanf(date_str, "%d/%d/%d", &d, &m, &y);
    long days = 0;
    for (int year = 1970; year < y; year++) {
        days += nam_nhuan(year) ? 366 : 365;
    }
    for (int month = 1; month < m; month++) {
        days += ngay_trong_thang(month, y);
    }
    days += (d - 1);
    return days;
}

// 6. Hàm chuyển Date sang "dd/mm/yyyy"
void date_to_str(struct Date d, char *buf) {
    sprintf(buf, "%02d/%02d/%04d", d.ngay, d.thang, d.nam);
}

// 7. Hàm kiểm tra ngày tháng năm hợp lệ
extern int kiem_tra_ngay_hop_le(const char *ngay_str);

// 8. Hàm tính ngày hiện tại
char* ngay_ht() {
    static char ngay_hien_tai[20];  
    time_t t_hien_tai = time(NULL);
    char *time_str_ht = ctime(&t_hien_tai);
    char month_str_ht[4];
    int day_ht, year_ht;
    const char *months = "JanFebMarAprMayJunJulAugSepOctNovDec";

    sscanf(time_str_ht, "%*s %3s %d %*s %d", month_str_ht, &day_ht, &year_ht);
    int month_ht = (strstr(months, month_str_ht) - months) / 3 + 1;

    snprintf(ngay_hien_tai, sizeof(ngay_hien_tai), "%02d/%02d/%04d", day_ht, month_ht, year_ht);
    return ngay_hien_tai;
}

// 9. Hàm nhập ngày mượn
int ngay_muon(struct Date *ngay_muon) {
    int valid = 0;
    char ngay_str[11];  

    while (!valid) {
        printf("  Nhập ngày mượn sách (dd/mm/yyyy): ");
        scanf("%10s", ngay_str); 
        if (kiem_tra_ngay_hop_le(ngay_str)) {
            sscanf(ngay_str, "%d/%d/%d", &ngay_muon->ngay, &ngay_muon->thang, &ngay_muon->nam);
            valid = 1; 
        } else {
            printf("  >> Ngày mượn không hợp lệ! Vui lòng nhập lại (dd/mm/yyyy).\n");
        }
    }
    return 1;
}

// 10. Hàm kiểm tra năm nhuận
extern int nam_nhuan(int year);

// 11. Hàm tính ngày dự kiến trả sách
void ngay_tra_dk(int index) {
    int ngay = ds_phieu.phieu[index].p_ngay_muon.ngay;
    int thang = ds_phieu.phieu[index].p_ngay_muon.thang;
    int nam = ds_phieu.phieu[index].p_ngay_muon.nam;

    // Cộng 7 ngày vào ngày mượn
    ngay += NGAY_MUON_TOI_DA;

    int ngay_trong_thang[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    extern int nam_nhuan(int nam);

    if (nam_nhuan(nam)) { 
        ngay_trong_thang[1] = 29;  
    }

    if (ngay > ngay_trong_thang[thang - 1]) {
        ngay -= ngay_trong_thang[thang - 1];  
        thang++;  

        if (thang > 12) {
            thang = 1; 
            nam++; 
        }
    }

    if (!nam_nhuan(nam)) {
        ngay_trong_thang[1] = 28;  
    }

    ds_phieu.phieu[index].p_ngay_tra_du_kien.ngay = ngay;
    ds_phieu.phieu[index].p_ngay_tra_du_kien.thang = thang;
    ds_phieu.phieu[index].p_ngay_tra_du_kien.nam = nam;

    printf("  Ngày dự kiến trả sách là: %02d/%02d/%04d\n", ngay, thang, nam);
}

// 12. Hàm kiểm tra ngày trả thực tế phải lớn hơn ngày mượn
int kiem_tra_ngay_tra_hop_le(const char *ngay_tra_thuc_te, const char *ngay_muon) {
    long ngay_muon_days = convert_to_days(ngay_muon);
    long ngay_tra_thuc_te_days = convert_to_days(ngay_tra_thuc_te);
    if (ngay_tra_thuc_te_days < ngay_muon_days) {
        return 0;  
    }
    return 1; 
}

// 13. So sánh ngày trả thực tế và ngày dự kiến trả sách
long kiem_tra_tra_sach(const char *ngay_tra_thuc_te, const char *ngay_tra_du_kien) {
    long thuc_te_days = convert_to_days(ngay_tra_thuc_te);
    long du_kien_days = convert_to_days(ngay_tra_du_kien);
    return thuc_te_days - du_kien_days;
}

// 14. Hàm nhập ngày trả sách thực tế
int ngay_tra_tt(struct Date *ngay_tra_tt) {
    int valid = 0;
    char ngay_str[11];  

    while (!valid) {
        printf("  Nhập ngày trả sách thực tế (dd/mm/yyyy): ");
        scanf("%10s", ngay_str);  

        if (kiem_tra_ngay_hop_le(ngay_str)) {
            sscanf(ngay_str, "%d/%d/%d", &ngay_tra_tt->ngay, &ngay_tra_tt->thang, &ngay_tra_tt->nam);
            valid = 1; 
        } else {
            printf("  >> Ngày trả không hợp lệ! Vui lòng nhập lại (dd/mm/yyyy).\n");
        }
    }
    return 1;
}

// 15. Hàm lưu danh sách phiếu mượn vào file
void luu_danh_sach_phieu(const char *file_phieu) {
    FILE *file = fopen(file_phieu, "w");
    if (file == NULL) {
        printf("Lỗi khi mở file để ghi.\n");
        return;
    }

    fprintf(file, "Mã độc giả|Ngày mượn|Ngày trả dự kiến|Ngày trả thực tế|Tổng số sách mượn|Tổng tiền phạt|Mã sách: Số lượng sách: Phạt trả trễ: Phạt mất sách\n");

    for (int i = 0; i < ds_phieu.tong_phieu; i++) {
        // Mã độc giả
        fprintf(file, "%d|", ds_phieu.phieu[i].p_ma_doc_gia);
        
        // Ngày mượn
        fprintf(file, "%02d/%02d/%04d|", ds_phieu.phieu[i].p_ngay_muon.ngay, ds_phieu.phieu[i].p_ngay_muon.thang, ds_phieu.phieu[i].p_ngay_muon.nam);
        
        // Ngày trả dự kiến
        fprintf(file, "%02d/%02d/%04d|", ds_phieu.phieu[i].p_ngay_tra_du_kien.ngay, ds_phieu.phieu[i].p_ngay_tra_du_kien.thang, ds_phieu.phieu[i].p_ngay_tra_du_kien.nam);
        
        // Ngày trả thực tế
        if (ds_phieu.phieu[i].p_ngay_tra_thuc_te.ngay != 0 && ds_phieu.phieu[i].p_ngay_tra_thuc_te.thang != 0 && ds_phieu.phieu[i].p_ngay_tra_thuc_te.nam != 0) {
            fprintf(file, "%02d/%02d/%04d|", ds_phieu.phieu[i].p_ngay_tra_thuc_te.ngay, ds_phieu.phieu[i].p_ngay_tra_thuc_te.thang, ds_phieu.phieu[i].p_ngay_tra_thuc_te.nam);
        } else {
            fprintf(file, "Chưa trả|");  
        }

        // Số lượng tổng các sách mượn
        fprintf(file, "%d|", ds_phieu.phieu[i].p_so_luong_sach);

        // Tổng tiền phạt
        fprintf(file, "%lld|", ds_phieu.phieu[i].p_tong_tien_phat);

        int so_loai_sach = 0;
        for (int j = 0; j < MAX_SACH_MUON; j++) {
            if (strlen(ds_phieu.phieu[i].sach_muon[j].p_ds_isbn) > 0) {
                so_loai_sach++;
            }
        }

        // Thông tin các sách mượn
        for (int j = 0; j < so_loai_sach; j++) {
            if (ds_phieu.phieu[i].sach_muon[j].p_ds_sl_sach > 0) {
                if (j > 0) {
                    fprintf(file, "|");
                }

                fprintf(file, "%s:%d:%lld:%lld", 
                        ds_phieu.phieu[i].sach_muon[j].p_ds_isbn,    //Mã sách
                        ds_phieu.phieu[i].sach_muon[j].p_ds_sl_sach, // Số lượng sách mượn
                        ds_phieu.phieu[i].sach_muon[j].p_phat_tre,      // Số tiền phạt trả sách trễ
                        ds_phieu.phieu[i].sach_muon[j].p_phat_mat);     // Số tiền phạt mất sách
            }
        }
        fprintf(file, "\n");
    }
    fclose(file);
}

// 16. Hàm đọc danh sách phiếu mượn (chưa trả sách) từ file
void doc_danh_sach_phieu_muon(const char *file_phieu) {
    FILE *file = fopen(file_phieu, "r");  
    if (file == NULL) {
        printf("Lỗi khi mở file để đọc.\n");
        return;
    }

    char header[512];
    fgets(header, sizeof(header), file);

    ds_phieu.tong_phieu = 0;
    char line[1024];
    while (fgets(line, sizeof(line), file) && ds_phieu.tong_phieu < MAX_PHIEU) {
        if (line[0] == '\n' || line[0] == '\0' || strlen(line) < 5) {
            continue;
        }
        int i = ds_phieu.tong_phieu;

        int result = sscanf(line, "%d|%d/%d/%d|%d/%d/%d|%d/%d/%d|%d|%lld|",
                             &ds_phieu.phieu[i].p_ma_doc_gia,
                             &ds_phieu.phieu[i].p_ngay_muon.ngay, &ds_phieu.phieu[i].p_ngay_muon.thang, &ds_phieu.phieu[i].p_ngay_muon.nam,
                             &ds_phieu.phieu[i].p_ngay_tra_du_kien.ngay, &ds_phieu.phieu[i].p_ngay_tra_du_kien.thang, &ds_phieu.phieu[i].p_ngay_tra_du_kien.nam,
                             &ds_phieu.phieu[i].p_ngay_tra_thuc_te.ngay, &ds_phieu.phieu[i].p_ngay_tra_thuc_te.thang, &ds_phieu.phieu[i].p_ngay_tra_thuc_te.nam,
                             &ds_phieu.phieu[i].p_so_luong_sach, &ds_phieu.phieu[i].p_tong_tien_phat);

        // Kiểm tra nếu ngày trả thực tế là "Chưa trả"
        if (strstr(line, "Chưa trả") != NULL) {
            ds_phieu.phieu[i].p_ngay_tra_thuc_te.ngay = 0;
            ds_phieu.phieu[i].p_ngay_tra_thuc_te.thang = 0;
            ds_phieu.phieu[i].p_ngay_tra_thuc_te.nam = 0;
        }

        if (result == 11 || strstr(line, "Chưa trả") != NULL) {
            if (ds_phieu.phieu[i].p_ma_doc_gia <= 0) {
                continue;  
            }
            ds_phieu.tong_phieu++;
        }

        // Thông tin các loại sách mượn trong phiếu
        char sach_muon_str[1024];
        char *sach_muon_ptr = strchr(line, '|'); 
        if (sach_muon_ptr != NULL) {
            sach_muon_ptr++;  
            strcpy(sach_muon_str, sach_muon_ptr);
        }

        int j = 0;
        char *token = strtok(sach_muon_str, "|");
        while (token != NULL && j < MAX_SACH_MUON) {
            // ISBN, số lượng sách, tiền phạt trễ, phạt mất
            int phat_tre, phat_mat;
            result = sscanf(token, "%49[^:]:%d:%lld:%lld", 
                             ds_phieu.phieu[i].sach_muon[j].p_ds_isbn,
                             &ds_phieu.phieu[i].sach_muon[j].p_ds_sl_sach,
                             &phat_tre, &phat_mat);

            if (result == 4) {
                ds_phieu.phieu[i].sach_muon[j].p_phat_tre = phat_tre;
                ds_phieu.phieu[i].sach_muon[j].p_phat_mat = phat_mat;
                j++;
            }
            token = strtok(NULL, "|");  
        }

        // Cập nhật số lượng sách mượn từ tất cả các loại sách
        int so_luong_sach_muon = 0;
        for (int k = 0; k < j; k++) {
            so_luong_sach_muon += ds_phieu.phieu[i].sach_muon[k].p_ds_sl_sach;
        }
        ds_phieu.phieu[i].p_so_luong_sach = so_luong_sach_muon;
    }

    fclose(file);
}

// 16. Hàm đọc danh sách tất cả các phiếu bao gồm cả phiếu mượn chưa trả và phiếu đã trả sách
void doc_danh_sach_phieu(const char *file_phieu) {
    FILE *file = fopen(file_phieu, "r");  
    if (file == NULL) {
        printf("Lỗi khi mở file để đọc.\n");
        return;
    }

    char header[512];
    fgets(header, sizeof(header), file);
    ds_phieu.tong_phieu = 0;
    char line[1024];
    while (fgets(line, sizeof(line), file) && ds_phieu.tong_phieu < MAX_PHIEU) {
        if (line[0] == '\n' || line[0] == '\0' || strlen(line) < 5) {
            continue;
        }
        int i = ds_phieu.tong_phieu;

        int result = sscanf(line, "%d|%d/%d/%d|%d/%d/%d|%d/%d/%d|%d|%lld|",
                             &ds_phieu.phieu[i].p_ma_doc_gia,
                             &ds_phieu.phieu[i].p_ngay_muon.ngay, &ds_phieu.phieu[i].p_ngay_muon.thang, &ds_phieu.phieu[i].p_ngay_muon.nam,
                             &ds_phieu.phieu[i].p_ngay_tra_du_kien.ngay, &ds_phieu.phieu[i].p_ngay_tra_du_kien.thang, &ds_phieu.phieu[i].p_ngay_tra_du_kien.nam,
                             &ds_phieu.phieu[i].p_ngay_tra_thuc_te.ngay, &ds_phieu.phieu[i].p_ngay_tra_thuc_te.thang, &ds_phieu.phieu[i].p_ngay_tra_thuc_te.nam,
                             &ds_phieu.phieu[i].p_so_luong_sach, &ds_phieu.phieu[i].p_tong_tien_phat);

        // Kiểm tra nếu ngày trả thực tế là "Chưa trả"
        if (strstr(line, "Chưa trả") != NULL) {
            ds_phieu.phieu[i].p_ngay_tra_thuc_te.ngay = 0;
            ds_phieu.phieu[i].p_ngay_tra_thuc_te.thang = 0;
            ds_phieu.phieu[i].p_ngay_tra_thuc_te.nam = 0;
        }

        if (result >= 11 || strstr(line, "Chưa trả") != NULL) {
            if (ds_phieu.phieu[i].p_ma_doc_gia <= 0) {
                continue;  
            }
            ds_phieu.tong_phieu++;
        }

        // Thông tin các loại sách mượn trong phiếu
        char sach_muon_str[1024];
        char *sach_muon_ptr = strchr(line, '|'); 
        if (sach_muon_ptr != NULL) {
            sach_muon_ptr++;  
            strcpy(sach_muon_str, sach_muon_ptr);
        }

        int j = 0;
        char *token = strtok(sach_muon_str, "|");
        while (token != NULL && j < MAX_SACH_MUON) {
            // ISBN, số lượng sách, tiền phạt trễ, phạt mất
            long long phat_tre, phat_mat;
            result = sscanf(token, "%49[^:]:%d:%lld:%lld", 
                             ds_phieu.phieu[i].sach_muon[j].p_ds_isbn,
                             &ds_phieu.phieu[i].sach_muon[j].p_ds_sl_sach,
                             &phat_tre, &phat_mat);

            if (result == 4) {
                ds_phieu.phieu[i].sach_muon[j].p_phat_tre = phat_tre;
                ds_phieu.phieu[i].sach_muon[j].p_phat_mat = phat_mat;
                j++;
            }
            token = strtok(NULL, "|");  
        }

        // Cập nhật số lượng sách mượn từ tất cả các loại sách
        int so_luong_sach_muon = 0;
        for (int k = 0; k < j; k++) {
            so_luong_sach_muon += ds_phieu.phieu[i].sach_muon[k].p_ds_sl_sach;
        }
        ds_phieu.phieu[i].p_so_luong_sach = so_luong_sach_muon;
    }

    fclose(file);
}

// 17. Hàm tìm kiếm sách
int tim_kiem_sach_trong_bo_nho(const char *isbn, int *so_quyen, double *gia_sach) {
    for (int i = 0; i < ds_sach.tong_so_sach; i++) {
        if (strcmp(ds_sach.sach[i].isbn, isbn) == 0) {
            *so_quyen = ds_sach.sach[i].so_quyen;
            *gia_sach = ds_sach.sach[i].gia_sach;
            printf("  -> Tìm thấy sách: %s (%s) - Còn %d quyển\n", 
                   ds_sach.sach[i].isbn, ds_sach.sach[i].ten_sach, *so_quyen);
            return 1; 
        }
    }
    printf("  -> Không tìm thấy sách có ISBN: %s\n", isbn);
    return 0;  
}

// 18. Hàm cập nhật sách trong bộ nhớ
int cap_nhat_sach_trong_bo_nho(const char *isbn, int so_luong_muon) {
    for (int i = 0; i < ds_sach.tong_so_sach; i++) {
        if (strcmp(ds_sach.sach[i].isbn, isbn) == 0) {
            if (ds_sach.sach[i].so_quyen >= so_luong_muon) {
                ds_sach.sach[i].so_quyen -= so_luong_muon; 
                return 1;  
            } else {
                printf("Không đủ sách trong kho để mượn.\n");
                return 0; 
            }
        }
    }
    return 0;  
}

// 19. Hàm cập nhật số sách khi trả
void cap_nhat_sach_khi_tra(const char *isbn, int so_luong_tra) {
    for (int i = 0; i < ds_sach.tong_so_sach; i++) {
        if (strcmp(ds_sach.sach[i].isbn, isbn) == 0) {
            ds_sach.sach[i].so_quyen += so_luong_tra;  
            printf("  -> Cập nhật sách %s: Hiện có %d quyển trong kho.\n", isbn, ds_sach.sach[i].so_quyen);
            return;
        } 
    }
}

// 20. Hàm lưu danh sách sách
extern void luu_danh_sach_sach(const char *file_sach);

// 21. Hàm đọc danh sách các loại sách
extern void doc_danh_sach_sach(const char *file_sach);

// 22. Hàm đọc và tìm kiếm mã độc giả trong file
int tim_kiem_doc_gia(const char *file_doc_gia, int ma_doc_gia) {
    FILE *file = fopen(file_doc_gia, "r");
    if (file == NULL) {
        printf("Lỗi khi mở file danh sách độc giả.\n");
        return 0; 
    }

    char buffer[256];
    fgets(buffer, sizeof(buffer), file); 

    while (fgets(buffer, sizeof(buffer), file)) {
        int id_doc_gia;
        char ho_ten[100];
        int result = sscanf(buffer, "%d|%99[^|]", &id_doc_gia, ho_ten); 

        if (result == 2) { 
            if (id_doc_gia == ma_doc_gia) {
                printf("-> Độc giả có tên %s\n", ho_ten);
                fclose(file);
                return 1; 
            }
        }
    }

    fclose(file);
}

//============================================================================================

// ========== CÁC HÀM CHÍNH ==========
// 3a. Hàm mượn sách
void lap_phieu_muon() {
    if (ds_phieu.tong_phieu >= MAX_PHIEU) {
        printf("  Đã đạt số lượng phiếu tối đa (%d).\n", MAX_PHIEU);
        return;
    }
    int i = ds_phieu.tong_phieu;

    doc_danh_sach_sach("danh_sach_sach.txt");
    printf("  Nhập mã độc giả: ");
    scanf("%d", &ds_phieu.phieu[i].p_ma_doc_gia);

    int f_ma = tim_kiem_doc_gia("danh_sach_doc_gia.txt", ds_phieu.phieu[i].p_ma_doc_gia);

    if (!f_ma) {
        printf("-> Mã độc giả không hợp lệ!\n");
        int _c; while ((_c = getchar()) != '\n' && _c != EOF);
        return; 
    }

    // Ngày mượn
    ngay_muon(&ds_phieu.phieu[ds_phieu.tong_phieu].p_ngay_muon);  

    // Ngày trả dự kiến
    ngay_tra_dk(ds_phieu.tong_phieu);

    // Tổng số sách muốn mượn
    printf("  Nhập số lượng sách muốn mượn (tối đa %d quyển): ", MAX_SACH_MUON);
    scanf("%d", &ds_phieu.phieu[ds_phieu.tong_phieu].p_so_luong_sach);
    int _c; while ((_c = getchar()) != '\n' && _c != EOF);  

    if (ds_phieu.phieu[ds_phieu.tong_phieu].p_so_luong_sach > MAX_SACH_MUON) {
        printf("Đã quá số lượng sách tối đa có thể mượn.\n");
        return;
    }

    int so_luong_con_lai = ds_phieu.phieu[ds_phieu.tong_phieu].p_so_luong_sach;
    for (int j = 0; j < ds_phieu.phieu[ds_phieu.tong_phieu].p_so_luong_sach && so_luong_con_lai > 0; ) {
        printf("\n  Số lượng sách có thể mượn là: %d\n", so_luong_con_lai);

        // Nhập ISBN sách cần mượn
        printf("  Nhap ISBN sach thu %d: ", j + 1);
        scanf("%99s",ds_phieu.phieu[ds_phieu.tong_phieu].sach_muon[j].p_ds_isbn);
        int _c2; while ((_c2 = getchar()) != '\n' && _c2 != EOF);
        
        if (strlen(ds_phieu.phieu[ds_phieu.tong_phieu].sach_muon[j].p_ds_isbn) == 0) {
            printf("  -> Mã ISBN không hợp lệ. Vui lòng nhập lại!\n");
            continue;
        }

        int so_quyen = 0;
        double gia_sach = 0;
        int f_sach = tim_kiem_sach_trong_bo_nho(ds_phieu.phieu[ds_phieu.tong_phieu].sach_muon[j].p_ds_isbn, &so_quyen, &gia_sach);
        
        if (f_sach) {
            if (so_quyen <= 0) {
                printf("  -> Đã hết sách trong kho!\n");
                continue;
            }
            printf("  Còn %d quyển trong kho. Bạn muốn mượn bao nhiêu quyển? ", so_quyen);

            // Nhập số lượng sách mượn
            int so_luong_muon;
            scanf("%d", &so_luong_muon);

            if (so_luong_muon <= 0 || so_luong_muon > so_quyen || so_luong_muon > so_luong_con_lai) {
                printf("  -> Số lượng mượn không hợp lệ!\n");
                continue;
            }

            ds_phieu.phieu[ds_phieu.tong_phieu].sach_muon[j].p_ds_sl_sach = so_luong_muon; // Lưu số lượng sách mượn

            // Giảm số lượng sách trong kho và số lượng còn lại cần mượn
            so_quyen -= so_luong_muon;
            so_luong_con_lai -= so_luong_muon;

            cap_nhat_sach_trong_bo_nho(ds_phieu.phieu[ds_phieu.tong_phieu].sach_muon[j].p_ds_isbn, so_luong_muon);

            printf("-> Bạn đã mượn thành công sách có mã %s. Còn %d quyển trong kho!\n", ds_phieu.phieu[ds_phieu.tong_phieu].sach_muon[j].p_ds_isbn, so_quyen);

            // Nếu trùng ISBN, cộng số lượng vào sách trước đó
            int found = 0;
            for (int k = 0; k < j; k++) {
                if (strcmp(ds_phieu.phieu[ds_phieu.tong_phieu].sach_muon[k].p_ds_isbn, ds_phieu.phieu[ds_phieu.tong_phieu].sach_muon[j].p_ds_isbn) == 0) {
                    ds_phieu.phieu[ds_phieu.tong_phieu].sach_muon[k].p_ds_sl_sach += so_luong_muon; 
                    ds_phieu.phieu[ds_phieu.tong_phieu].sach_muon[j].p_ds_sl_sach = 0; 
                    found = 1;
                    break;
                }
            }

            if (!found) {
                j++;
            }

        } else {
            printf("  -> Mã sách không hợp lệ hoặc lỗi số lượng. Nhập lại!\n");
            printf("  -> Các mã sách có sẵn:\n");
            for (int k = 0; k < ds_sach.tong_so_sach; k++) {
                printf("     %s - %s\n", ds_sach.sach[k].isbn, ds_sach.sach[k].ten_sach);
            }
        }

        if (so_luong_con_lai == 0) {
            printf("\n -> Đã đạt giới hạn số lượng mượn cho phiếu này.\n");
            break;
        }
    }

    luu_danh_sach_sach("danh_sach_sach.txt");
    ds_phieu.phieu[ds_phieu.tong_phieu].p_so_luong_sach -= so_luong_con_lai;
    ds_phieu.tong_phieu++; 
    printf(">> Lập phiếu mượn thành công!\n");
    luu_danh_sach_phieu("danh_sach_phieu_muon_tra.txt");
    remove_buffer(); 
}

// 3b. Hàm xem danh sách phiếu
void danh_sach_phieu() {
    doc_danh_sach_phieu("danh_sach_phieu_muon_tra.txt");
    printf("\n===== DANH SÁCH PHIẾU MƯỢN TRẢ=====\n");

    if (ds_phieu.tong_phieu == 0) {
        printf(">> Chưa có phiếu nào!\n");
        remove_buffer();
        return;
    }  

    for (int i = 0; i < ds_phieu.tong_phieu; i++) {
        printf("\nPhiếu %d:\n", i + 1);

        // In mã độc giả
        printf("  Mã độc giả: %d\n", ds_phieu.phieu[i].p_ma_doc_gia);
        
        // In ngày mượn
        printf("  Ngày mượn: %02d/%02d/%04d\n", 
               ds_phieu.phieu[i].p_ngay_muon.ngay, 
               ds_phieu.phieu[i].p_ngay_muon.thang, 
               ds_phieu.phieu[i].p_ngay_muon.nam);
        
        // In ngày trả dự kiến
        printf("  Ngày trả dự kiến: %02d/%02d/%04d\n", 
               ds_phieu.phieu[i].p_ngay_tra_du_kien.ngay, 
               ds_phieu.phieu[i].p_ngay_tra_du_kien.thang, 
               ds_phieu.phieu[i].p_ngay_tra_du_kien.nam);
        
        // In ngày trả thực tế 
        if (ds_phieu.phieu[i].p_ngay_tra_thuc_te.ngay != 0 && 
            ds_phieu.phieu[i].p_ngay_tra_thuc_te.thang != 0 && 
            ds_phieu.phieu[i].p_ngay_tra_thuc_te.nam != 0) {
            printf("  Ngày trả thực tế: %02d/%02d/%04d\n", 
                   ds_phieu.phieu[i].p_ngay_tra_thuc_te.ngay, 
                   ds_phieu.phieu[i].p_ngay_tra_thuc_te.thang, 
                   ds_phieu.phieu[i].p_ngay_tra_thuc_te.nam);
        } else {
            printf("  Ngày trả thực tế: Chưa trả\n");
        }

        printf("  Tổng số sách mượn: %d quyển, bao gồm:\n", ds_phieu.phieu[i].p_so_luong_sach);
        
        // In danh sách các sách mượn
        for (int j = 0; j < MAX_SACH_MUON; j++) {
            if (strlen(ds_phieu.phieu[i].sach_muon[j].p_ds_isbn) > 0 && 
                ds_phieu.phieu[i].sach_muon[j].p_ds_sl_sach > 0) {
                printf("    - ISBN: %s | Số lượng: %d quyển | Phạt trễ: %lld VND | Phạt mất: %lld VND\n", 
                       ds_phieu.phieu[i].sach_muon[j].p_ds_isbn,
                       ds_phieu.phieu[i].sach_muon[j].p_ds_sl_sach,
                       ds_phieu.phieu[i].sach_muon[j].p_phat_tre,
                       ds_phieu.phieu[i].sach_muon[j].p_phat_mat);
            }
        }

        // In tổng tiền phạt
        if (ds_phieu.phieu[i].p_tong_tien_phat != 0) {
            printf("  Tổng tiền phạt: %lld VND\n", ds_phieu.phieu[i].p_tong_tien_phat);
        } else {
            printf("  Tổng tiền phạt: 0 VND\n");
        }
        printf("════════════════════════════════════════\n");
    }   
    remove_buffer(); 
}

// 3c. Hàm trả sách
void tra_sach() {
    doc_danh_sach_phieu_muon("danh_sach_phieu_muon_tra.txt");

    if (ds_phieu.tong_phieu == 0) {
        printf("-> Chưa có phiếu mượn nào để trả!\n");
        remove_buffer();
        return;
    }

    int ma;
    printf("  Nhập mã độc giả cần trả sách: ");
    scanf("%d", &ma);

    int f_ma = tim_kiem_doc_gia("danh_sach_doc_gia.txt", ma);

    if (!f_ma) {
        printf("-> Mã độc giả không hợp lệ!\n");
        int _c; while ((_c = getchar()) != '\n' && _c != EOF);
        return; 
    }

    int found = 0;
    for (int i = 0; i < ds_phieu.tong_phieu; i++) {
        if (ds_phieu.phieu[i].p_ma_doc_gia == ma) {
        if (ds_phieu.phieu[i].p_ngay_tra_thuc_te.ngay != 0) {
            printf("-> Độc giả đã trả sách.\n");
            found = 1;  
            break;
        }

        found = 1;
        printf("-> Độc giả có lịch sử mượn sách: \n");
        printf("  Ngày mượn là: %02d/%02d/%04d\n", ds_phieu.phieu[i].p_ngay_muon.ngay, 
                                                ds_phieu.phieu[i].p_ngay_muon.thang,
                                                ds_phieu.phieu[i].p_ngay_muon.nam);
        printf("  Ngày trả dự kiến là: %02d/%02d/%04d\n", ds_phieu.phieu[i].p_ngay_tra_du_kien.ngay,
                                                        ds_phieu.phieu[i].p_ngay_tra_du_kien.thang,
                                                        ds_phieu.phieu[i].p_ngay_tra_du_kien.nam);
        printf("  Tổng số sách đã mượn là: %d quyển.\n",ds_phieu.phieu[i].p_so_luong_sach);

        // Ngày trả thực tế
        int valid = 0;
        while (!valid) {
            ngay_tra_tt(&ds_phieu.phieu[i].p_ngay_tra_thuc_te);
            char s_ngay_tra[11], s_ngay_muon[11];
            date_to_str(ds_phieu.phieu[i].p_ngay_tra_thuc_te, s_ngay_tra);
            date_to_str(ds_phieu.phieu[i].p_ngay_muon, s_ngay_muon);
            if (!kiem_tra_ngay_tra_hop_le(s_ngay_tra, s_ngay_muon)) {
                printf("-> Ngày trả thực tế không hợp lệ! Ngày trả phải lớn hơn ngày mượn.\n");
            } else {
                valid = 1;
            }
        }

        // Phạt tiền khi trả trễ ngày hẹn (5000 VND/ ngày)
        char s_ngay_tra2[11], s_ngay_du_kien[11];
        date_to_str(ds_phieu.phieu[i].p_ngay_tra_thuc_te, s_ngay_tra2);
        date_to_str(ds_phieu.phieu[i].p_ngay_tra_du_kien, s_ngay_du_kien);
        long so_ngay_tre = kiem_tra_tra_sach(s_ngay_tra2, s_ngay_du_kien);

        long long tong_phat_tre = (so_ngay_tre > 0) ? (long long)so_ngay_tre * PHI_PHAT_MOI_NGAY : 0;

        if (so_ngay_tre <= 0) {
            printf("  -> Trả sách đúng hạn!\n");
            tong_phat_tre = 0;
        } else {
            printf("  -> Trả trễ %ld ngày.\n", so_ngay_tre);
            printf("  -> Số tiền bị phạt khi trả trễ sách là %lld VND. (5000 VND/ ngày)\n",tong_phat_tre);
        }

        // Đếm số loại sách khác nhau được mượn
        int so_loai_sach = 0;
        for (int j = 0; j < MAX_SACH_MUON; j++) {
            if (strlen(ds_phieu.phieu[i].sach_muon[j].p_ds_isbn) > 0) {
                so_loai_sach++;
            }
        }

        printf("  Sách đã mượn là:\n");
        for (int j = 0; j < so_loai_sach; j++) {
            printf("  - Mã %s : %d quyển.\n", ds_phieu.phieu[i].sach_muon[j].p_ds_isbn, 
                    ds_phieu.phieu[i].sach_muon[j].p_ds_sl_sach);
        }

        // Phạt tiền khi mất sách (200% giá sách)
        for (int j = 0; j < so_loai_sach; j++) {
            int mat_sach;
            printf("  Sách ISBN %s có bị mất không? (Nhập 1: Có hoặc Số bất kì: Không): ", 
                   ds_phieu.phieu[i].sach_muon[j].p_ds_isbn);
            scanf("%d", &mat_sach);
            int _c; while ((_c = getchar()) != '\n' && _c != EOF);

            if (mat_sach == 1) {
                int so_quyen_mat = 0;
                int valid_mat = 0;
                while (!valid_mat) {
                    printf("  Số quyển bị mất là: ");
                    scanf("%d", &so_quyen_mat);
                    int _c2; while ((_c2 = getchar()) != '\n' && _c2 != EOF);

                    if (so_quyen_mat <= 0) {
                        printf("  -> Số quyển phải lớn hơn 0.\n");
                    } else if (so_quyen_mat > ds_phieu.phieu[i].sach_muon[j].p_ds_sl_sach) {
                        printf("  -> Số lượng sách mất không thể nhiều hơn số đã mượn (%d quyển).\n", 
                               ds_phieu.phieu[i].sach_muon[j].p_ds_sl_sach);
                    } else {
                        valid_mat = 1; 
                    }
                }

                doc_danh_sach_sach("danh_sach_sach.txt");
                int idx = -1;
                for(int k=0;k<ds_sach.tong_so_sach;k++){

                    if(strcmp(ds_phieu.phieu[i].sach_muon[j].p_ds_isbn,ds_sach.sach[k].isbn) == 0){
                        idx = k;
                        break;
                    }
                }
                if (idx != -1) {
                    long long phat_mat_sach = (long long)(2.0 * ds_sach.sach[idx].gia_sach * so_quyen_mat);
                    ds_phieu.phieu[i].sach_muon[j].p_phat_mat = phat_mat_sach;  
                    ds_phieu.phieu[i].sach_muon[j].p_phat_tre = tong_phat_tre;  
                    printf("  -> Mất %d quyển! Phạt 200%% giá sách: %lld VND\n", so_quyen_mat, phat_mat_sach);
                
                    // Cập nhật lại sách khi mất
                    int so_con_lai = ds_phieu.phieu[i].sach_muon[j].p_ds_sl_sach - so_quyen_mat;
                    cap_nhat_sach_khi_tra(ds_phieu.phieu[i].sach_muon[j].p_ds_isbn, so_con_lai);
                }
            } else {

                // Cập nhật lại sách khi không mất
                ds_phieu.phieu[i].sach_muon[j].p_phat_mat = 0; 
                ds_phieu.phieu[i].sach_muon[j].p_phat_tre = tong_phat_tre;               
                printf("  -> Đã trả toàn bộ %d quyển sách.\n", ds_phieu.phieu[i].sach_muon[j].p_ds_sl_sach);
                doc_danh_sach_sach("danh_sach_sach.txt");
                cap_nhat_sach_khi_tra(ds_phieu.phieu[i].sach_muon[j].p_ds_isbn, ds_phieu.phieu[i].sach_muon[j].p_ds_sl_sach);
            }
        }

            ds_phieu.phieu[i].p_tong_tien_phat = 0;
            for (int j = 0; j < so_loai_sach; j++) {
                ds_phieu.phieu[i].p_tong_tien_phat += (ds_phieu.phieu[i].sach_muon[j].p_phat_tre + ds_phieu.phieu[i].sach_muon[j].p_phat_mat);
            }

            printf("  ===== TỔNG TIỀN PHẠT: %lld VND =====\n\n", ds_phieu.phieu[i].p_tong_tien_phat);
            luu_danh_sach_sach("danh_sach_sach.txt");
            luu_danh_sach_phieu("danh_sach_phieu_muon_tra.txt");
            printf(">> Trả sách thành công!\n");
            break;  
        }
    }
    if (!found) {
        printf(">> Không tìm thấy phiếu mượn nào của độc giả trên!\n");
    }
    remove_buffer();
}

// 3. Hàm quản lý menu phiếu mượn
void quan_ly_phieu() {
    int chon;
    printf("\n===== MENU PHIẾU MƯỢN SÁCH =====\n");
    printf("1. Lập phiếu mượn sách\n");
    printf("2. Xem danh sách phiếu\n");
    printf("3. Trả sách\n");
    printf("0. Quay lại\n");
    
    if (!read_int_safe("Chọn chức năng: ", &chon)) {
        printf("  -> Nhập không hợp lệ!\n");
        return;
    }

    switch (chon) {
        case 1:
            lap_phieu_muon();
            break;
        case 2:
            danh_sach_phieu();
            break;
        case 3:
            tra_sach();
            break;
        case 0:
            return;
        default:
            printf("Chọn không hợp lệ. Thử lại nhé!\n");
    }
}
