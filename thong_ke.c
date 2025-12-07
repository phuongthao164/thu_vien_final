#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#include <locale.h>
#include <windows.h>
#include "sach.h"
#include "doc_gia.h"
#include "phieu_muon_tra.h"
#include "thong_ke.h"

// Khai báo giá trị mặc định
#define MAX_LEN           100
#define MAX_SACH_MUON     10
#define NGAY_MUON_TOI_DA  7
#define MAX_PHIEU         200

// Phiếu mượn sách
extern struct DS_PhieuMuonTra ds_phieu;

// Sách
extern struct DS_Sach ds_sach;

// Độc giả
extern struct DS_DocGia ds_doc_gia;

//============================================================================================

// ========== CÁC HÀM BỔ SUNG CHO HÀM CHÍNH ==========
// 1. Hàm đọc danh sách các loại sách
extern void doc_danh_sach_sach(const char *file_sach);

// 2. Hàm đọc danh sách độc giả từ file
extern void doc_danh_sach_doc_gia(const char *file_doc_gia);

// 3. Hàm đọc danh sách phiếu mượn từ file
extern void doc_danh_sach_phieu_muon(const char *file_phieu);

// 4. Hàm chuyển Date sang "dd/mm/yyyy"
extern void date_to_str(struct Date d, char *buf);

// 5. Hàm chuyển dạng "dd/mm/yyyy" sang tổng số ngày
extern long convert_to_days(const char *date_str);

// 6. Hàm xóa bộ nhớ đệm
extern void remove_buffer();

// 7. Hàm bổ sung chức năng chọn option menu quản lý
extern int read_int_safe(const char *prompt, int *out);

//============================================================================================

// ========== CÁC HÀM CHÍNH ==========
// 5a. Thống kê số lượng sách trong thư viện
void thong_ke_tong_sach() {
    printf("\n=== THỐNG KÊ TỔNG SỐ SÁCH TRONG THƯ VIỆN ===\n");
    doc_danh_sach_sach("danh_sach_sach.txt");
    printf("  Tổng số loại sách: %d loại.\n", ds_sach.tong_so_sach);
    if(ds_sach.tong_so_sach==0){
        printf("Không có sách trong thư viện");
        return;
    } else {
    printf(" Bao gồm: \n");
        for (int i = 0; i < ds_sach.tong_so_sach; i++) {
            printf("  - Sách %s : %s, %d quyển\n", ds_sach.sach[i].isbn, ds_sach.sach[i].ten_sach, ds_sach.sach[i].so_quyen);
        }
    }
    remove_buffer();    
}

// 5b. Thống kê số lượng sách theo thể loại
void thong_ke_the_loai() {
    printf("\n=== THỐNG KÊ SÁCH THEO THỂ LOẠI ===\n");
    doc_danh_sach_sach("danh_sach_sach.txt");

    if (ds_sach.tong_so_sach == 0) {
        printf("  -> Không có sách nào trong thư viện.\n");
        return;
    }

    struct LoaiSach {
        char ten_loai[500];
        int dem_sach;
    };

    struct ThongKeLoaiSach {
        struct LoaiSach ds_loai[500];
        int so_loai;        
    };
    struct ThongKeLoaiSach tk_loai = {0};

    for (int i = 0; i < ds_sach.tong_so_sach; i++) {
        int found = 0;
        for (int j = 0; j < tk_loai.so_loai; j++) {
            if (strcmp(tk_loai.ds_loai[j].ten_loai, ds_sach.sach[i].the_loai) == 0) {
                tk_loai.ds_loai[j].dem_sach += ds_sach.sach[i].so_quyen;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(tk_loai.ds_loai[tk_loai.so_loai].ten_loai, ds_sach.sach[i].the_loai);
            tk_loai.ds_loai[tk_loai.so_loai].dem_sach = ds_sach.sach[i].so_quyen;
            tk_loai.so_loai++;
        }
    }

    printf("Hiện tại trong thư viện có %d loại sách. Bao gồm:\n", tk_loai.so_loai);
    for (int i = 0; i < tk_loai.so_loai; i++) {
        printf("%d. %-20s: %d quyển\n", i + 1, tk_loai.ds_loai[i].ten_loai, tk_loai.ds_loai[i].dem_sach);
    }
    remove_buffer();
}

// 5c. Thống kê số lượng độc giả
void thong_ke_tong_doc_gia() {
    printf("\n=== THỐNG KÊ TỔNG SỐ LƯỢNG ĐỘC GIẢ ===\n");
    doc_danh_sach_doc_gia("danh_sach_doc_gia.txt");

    int count_doc_gia = 0;
    for (int i = 0; i < ds_doc_gia.tong_so_doc_gia; i++) {
            count_doc_gia++;  
    }
    printf("\nTổng số lượng độc giả hiện có trong thư viện: %d độc giả\n", count_doc_gia);
    for (int i = 0; i < ds_doc_gia.tong_so_doc_gia; i++) {
        if (ds_doc_gia.doc_gia[i].ho_ten[0] != '\0') {  
            printf(" - Độc giả có ID %d: %s\n", ds_doc_gia.doc_gia[i].id_doc_gia, ds_doc_gia.doc_gia[i].ho_ten);
        }
    }
    remove_buffer();
}

// 5d. Thống kê số lượng độc giả theo giới tính
void thong_ke_doc_gia_theo_gioi_tinh() {
    doc_danh_sach_doc_gia("danh_sach_doc_gia.txt");
    int nam = 0, nu = 0, khac = 0;

    if (ds_doc_gia.tong_so_doc_gia == 0) {
        printf("Không có độc giả nào trong danh sách.\n");
        remove_buffer();
        return;
    }

    for (int i = 0; i < ds_doc_gia.tong_so_doc_gia; i++) {
        if (ds_doc_gia.doc_gia[i].ho_ten[0] == '\0') continue; 

        if (strcmp(ds_doc_gia.doc_gia[i].gioi_tinh, "Nam") == 0)
            nam++;
        else if (strcmp(ds_doc_gia.doc_gia[i].gioi_tinh, "Nữ") == 0)
            nu++;
        else
            khac++;
    }

    printf("\n=== THỐNG KÊ ĐỘC GIẢ THEO GIỚI TÍNH ===\n");
    printf("Nam : %d độc giả\n ", nam);
    printf("Nữ  : %d độc giả\n", nu);
    printf("Khác: %d độc giả\n", khac);
    remove_buffer();
}

// 5e. Thống kê số sách đang được mượn
void thong_ke_sach_dang_muon() {
    struct SachMuon{
        char isbn_dang_muon[50];    // Mã sách đang được mượn
        int so_luong_dang_muon;    // Số cuốn sách đang được mượn
    };

    struct ThongKeSachMuon{
        struct SachMuon sach_dang_muon[50];
        int tong_sach_dang_muon;    //Tổng các loại sách đang được mượn
    };

    struct ThongKeSachMuon tk_sach_muon = {0};
    doc_danh_sach_phieu_muon("danh_sach_phieu_muon_tra.txt");
    for (int i = 0; i < ds_phieu.tong_phieu; i++) {
        if (ds_phieu.phieu[i].p_ngay_tra_thuc_te.ngay == 0 && 
            ds_phieu.phieu[i].p_ngay_tra_thuc_te.thang == 0 && 
            ds_phieu.phieu[i].p_ngay_tra_thuc_te.nam == 0) {

            for (int j = 0; j < MAX_SACH_MUON; j++) {
                if (strlen(ds_phieu.phieu[i].sach_muon[j].p_ds_isbn) == 0 || 
                    ds_phieu.phieu[i].sach_muon[j].p_ds_isbn <= 0) {
                    continue;
                }

                // Tìm ISBN này trong danh sách thống kê
                int found = 0;
                for (int k = 0; k < tk_sach_muon.tong_sach_dang_muon; k++) {
                    if (strcmp(ds_phieu.phieu[i].sach_muon[j].p_ds_isbn, 
                              tk_sach_muon.sach_dang_muon[k].isbn_dang_muon) == 0) {
                        tk_sach_muon.sach_dang_muon[k].so_luong_dang_muon += 
                            ds_phieu.phieu[i].sach_muon[j].p_ds_sl_sach;
                        found = 1;
                        break;
                    }
                }

                // Nếu chưa có thì thêm mới trong danh sách thống kê
                if (!found && tk_sach_muon.tong_sach_dang_muon < 50) {
                    int t = tk_sach_muon.tong_sach_dang_muon;
                    strcpy(tk_sach_muon.sach_dang_muon[t].isbn_dang_muon, 
                          ds_phieu.phieu[i].sach_muon[j].p_ds_isbn);
                    tk_sach_muon.sach_dang_muon[t].so_luong_dang_muon = 
                        ds_phieu.phieu[i].sach_muon[j].p_ds_sl_sach;
                    tk_sach_muon.tong_sach_dang_muon++;
                }
            }
        }
    }

    printf("\n===== THỐNG KÊ SÁCH ĐANG ĐƯỢC MƯỢN =====\n");

    if (tk_sach_muon.tong_sach_dang_muon == 0) {
        printf(">> Hiện không có sách nào đang được mượn.\n");
        remove_buffer();
        return;
    }

    // In danh sách thống kê
    doc_danh_sach_sach("danh_sach_sach.txt");
    printf(" Có %d loại sách đang được mượn, bao gồm: \n",tk_sach_muon.tong_sach_dang_muon);
    for (int k = 0; k < tk_sach_muon.tong_sach_dang_muon; k++) {
        char ten[100] = "Không xác định";
        for (int s = 0; s < ds_sach.tong_so_sach; s++) {
            if (strcmp(tk_sach_muon.sach_dang_muon[k].isbn_dang_muon, ds_sach.sach[s].isbn) == 0) {
                strcpy(ten, ds_sach.sach[s].ten_sach);
                break;
            }
        }

        printf("  - Mã %s: Sách %s - số lượng %d quyển.\n", 
               tk_sach_muon.sach_dang_muon[k].isbn_dang_muon, 
               ten, 
               tk_sach_muon.sach_dang_muon[k].so_luong_dang_muon);
    }
    remove_buffer();
}

// 5f. Thống kê danh sách độc giả bị trễ hạn
void thong_ke_doc_gia_tre_han() {
    printf("\n===== THỐNG KÊ ĐỘC GIẢ TRỄ HẠN =====\n");
    
    doc_danh_sach_phieu_muon("danh_sach_phieu_muon_tra.txt");
    doc_danh_sach_doc_gia("danh_sach_doc_gia.txt");
    
    if (ds_phieu.tong_phieu == 0) {
        printf("  -> Không có phiếu mượn nào trong hệ thống.\n");
        remove_buffer();
        return;
    }
    
    int found = 0;   
    for (int i = 0; i < ds_phieu.tong_phieu; i++) {
        if (ds_phieu.phieu[i].p_ngay_tra_thuc_te.ngay == 0 && 
            ds_phieu.phieu[i].p_ngay_tra_thuc_te.thang == 0 && 
            ds_phieu.phieu[i].p_ngay_tra_thuc_te.nam == 0) {
            
            char ngay_tra_du_kien_str[11];
            date_to_str(ds_phieu.phieu[i].p_ngay_tra_du_kien, ngay_tra_du_kien_str);
            long ngay_tra_du_kien_days = convert_to_days(ngay_tra_du_kien_str);
            
            time_t now = time(NULL);
            struct tm *timeinfo = localtime(&now);
            char ngay_hom_nay_str[11];
            sprintf(ngay_hom_nay_str, "%02d/%02d/%04d", 
                    timeinfo->tm_mday, 
                    timeinfo->tm_mon + 1, 
                    timeinfo->tm_year + 1900);
            long ngay_hom_nay_days = convert_to_days(ngay_hom_nay_str);
            
            if (ngay_hom_nay_days > ngay_tra_du_kien_days) {
                char ten_doc_gia[100] = "Không xác định";
                for (int j = 0; j < ds_doc_gia.tong_so_doc_gia; j++) {
                    if (ds_doc_gia.doc_gia[j].id_doc_gia == ds_phieu.phieu[i].p_ma_doc_gia) {
                        strcpy(ten_doc_gia, ds_doc_gia.doc_gia[j].ho_ten);
                        break;
                    }
                }
                
                long so_ngay_tre = ngay_hom_nay_days - ngay_tra_du_kien_days;
                printf("  - Độc giả ID %d (%s): Trễ %ld ngày | %d quyển sách\n", 
                       ds_phieu.phieu[i].p_ma_doc_gia, 
                       ten_doc_gia,
                       so_ngay_tre,
                       ds_phieu.phieu[i].p_so_luong_sach);
                found = 1;
            }
        }
    }
    
    if (!found) {
        printf("  -> Hiện không có độc giả nào bị trễ hạn.\n");
    }
    remove_buffer();
}

// 5. Hàm quản lý menu thống kê
void thong_ke_co_ban() {
    int chon;
    printf("\n===== MENU THỐNG KÊ =====\n");
    printf("1. Tổng số sách trong thư viện\n");
    printf("2. Số lượng sách theo thể loại\n");
    printf("3. Tổng số độc giả\n");
    printf("4. Độc giả theo giới tính\n");
    printf("5. Sách đang được mượn\n");
    printf("6. Độc giả bị trễ hạn\n");
    printf("0. Quay lại\n");

    if (!read_int_safe("Chọn chức năng: ", &chon)) {
        printf("  -> Nhập không hợp lệ!\n");
        return;
    }

    switch (chon) {
        case 1: thong_ke_tong_sach(); 
        break;
        case 2: thong_ke_the_loai(); 
        break;
        case 3: thong_ke_tong_doc_gia(); 
        break;
        case 4: thong_ke_doc_gia_theo_gioi_tinh(); 
        break;
        case 5: thong_ke_sach_dang_muon(); 
        break;
        case 6: thong_ke_doc_gia_tre_han(); 
        break;
        case 0: 
        return;
        default: printf("Chọn không hợp lệ. Thử lại nhé!\n");
    }
}

