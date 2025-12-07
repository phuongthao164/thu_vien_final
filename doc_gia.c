#include <stdio.h>
#include <string.h>
#include <time.h>
#include <locale.h>
#include <windows.h>
#include "doc_gia.h"

// Khai báo giá trị mặc định
#define MAX_LEN 100
#define MAX_USERS 100

 // Khai báo danh sách độc giả
struct DS_DocGia ds_doc_gia = {0};

// CÁC HÀM BỔ SUNG CHO HÀM CHÍNH
// Hàm lưu danh sách độc giả vào file
void luu_danh_sach_doc_gia(const char *file_doc_gia) {
    FILE *file = fopen(file_doc_gia, "w");
    if (file == NULL) {
        printf("Lỗi khi mở file để ghi.\n");
        return;
    }

    // Header
    fprintf(file, "ID|Họ tên|CMND|Ngày sinh|Giới tính|Email|Địa chỉ|Ngày lập thẻ|Ngày hết hạn thẻ\n");

    for (int i = 0; i < ds_doc_gia.tong_so_doc_gia; i++) {
        struct DocGia *dg = &ds_doc_gia.doc_gia[i];

        fprintf(file,
            "%d|%s|%s|%s|%s|%s|%s|%02d/%02d/%04d|%02d/%02d/%04d\n",
            dg->id_doc_gia,
            dg->ho_ten,
            dg->cmnd,
            dg->ngay_sinh,
            dg->gioi_tinh,
            dg->email,
            dg->dia_chi,
            dg->ngay_lap_the.ngay,
            dg->ngay_lap_the.thang,
            dg->ngay_lap_the.nam,
            dg->ngay_het_han_the.ngay,
            dg->ngay_het_han_the.thang,
            dg->ngay_het_han_the.nam
        );
    }

    fclose(file);
    printf("Đã lưu danh sách độc giả vào file: %s\n", file_doc_gia);
}

// Hàm đọc danh sách độc giả từ file
void doc_danh_sach_doc_gia(const char *file_doc_gia) {
    FILE *file = fopen(file_doc_gia, "r");
    if (file == NULL) {
        printf("Lỗi khi mở file để đọc.\n");
        return;
    }

    ds_doc_gia.tong_so_doc_gia = 0;

    // Header
    char buffer[512];
    fgets(buffer, sizeof(buffer), file);

    // Đọc từng dòng dữ liệu
    while (fgets(buffer, sizeof(buffer), file)) {

        // Xóa newline
        strip_newline(buffer);

        // Bỏ qua dòng rỗng
        if (strlen(buffer) == 0) continue;

        struct DocGia *dg = &ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia];

        char *token = strtok(buffer, "|");
        if (!token) continue;
        dg->id_doc_gia = atoi(token);

        token = strtok(NULL, "|");
        strcpy(dg->ho_ten, token ? token : "");

        token = strtok(NULL, "|");
        strcpy(dg->cmnd, token ? token : "");

        token = strtok(NULL, "|");
        strcpy(dg->ngay_sinh, token ? token : "");

        token = strtok(NULL, "|");
        strcpy(dg->gioi_tinh, token ? token : "");

        token = strtok(NULL, "|");
        strcpy(dg->email, token ? token : "");

        token = strtok(NULL, "|");
        strcpy(dg->dia_chi, token ? token : "");

        // Ngày lập thẻ
        token = strtok(NULL, "|");
        if (token) {
            sscanf(token, "%d/%d/%d",
                   &dg->ngay_lap_the.ngay,
                   &dg->ngay_lap_the.thang,
                   &dg->ngay_lap_the.nam);
        }

        // Ngày hết hạn thẻ
        token = strtok(NULL, "|");
        if (token) {
            sscanf(token, "%d/%d/%d",
                   &dg->ngay_het_han_the.ngay,
                   &dg->ngay_het_han_the.thang,
                   &dg->ngay_het_han_the.nam);
        }

        ds_doc_gia.tong_so_doc_gia++;
    }

    fclose(file);
}

// a. Hàm tính ngày lập thẻ (ngày hiện tại)
void ngay_lap(int index) {
    time_t t_hien_tai = time(NULL);
    struct tm *info = localtime(&t_hien_tai);

    ds_doc_gia.doc_gia[index].ngay_lap_the.ngay  = info->tm_mday;
    ds_doc_gia.doc_gia[index].ngay_lap_the.thang = info->tm_mon + 1;
    ds_doc_gia.doc_gia[index].ngay_lap_the.nam   = info->tm_year + 1900;

    printf("  Ngày lập thẻ là: %02d/%02d/%04d\n",
        ds_doc_gia.doc_gia[index].ngay_lap_the.ngay,
        ds_doc_gia.doc_gia[index].ngay_lap_the.thang,
        ds_doc_gia.doc_gia[index].ngay_lap_the.nam);
}

// b. Hàm tính ngày hết hạn thẻ
void ngay_het_han(int index) {
    time_t t = time(NULL);
    struct tm *info = localtime(&t);

    info->tm_year += 4;      // thêm 4 năm
    mktime(info);            

    ds_doc_gia.doc_gia[index].ngay_het_han_the.ngay  = info->tm_mday;
    ds_doc_gia.doc_gia[index].ngay_het_han_the.thang = info->tm_mon + 1;
    ds_doc_gia.doc_gia[index].ngay_het_han_the.nam   = info->tm_year + 1900;

    printf("  Ngày hết hạn thẻ là: %02d/%02d/%04d\n",
        ds_doc_gia.doc_gia[index].ngay_het_han_the.ngay,
        ds_doc_gia.doc_gia[index].ngay_het_han_the.thang,
        ds_doc_gia.doc_gia[index].ngay_het_han_the.nam);
}

// c. Hàm xóa bộ nhớ đệm
void remove_buffer() {
    printf("\n(Nhấn Enter để quay lại menu) ");
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
    getchar();
} 

// d. Hàm bổ sung chức năng chọn option menu quản lý
int read_int_safe(const char *prompt, int *out) {
    char buf[64];
    printf("%s", prompt);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    return (sscanf(buf, "%d", out) == 1);
}

// e. Hàm kiểm tra CMND đúng 12 số
int kiem_tra_cmnd_hop_le(char *cmnd_check) {
    int len = strlen(cmnd_check);
    
    if (len != 12) {
        return 0;
    }    
    for (int i = 0; i < len; i++) {
        if (cmnd_check[i] < '0' || cmnd_check[i] > '9') {
            return 0;
        }
    }
    return 1;
}

// f. Hàm kiểm tra CMND bị trùng
int kiem_tra_cmnd_trung(char *cmnd_check, int index) {
    for (int i = 0; i < ds_doc_gia.tong_so_doc_gia; i++) {
        if (i == index) continue;       
        if (ds_doc_gia.doc_gia[i].cmnd[0] == '\0') continue;       
        if (strcmp(cmnd_check, ds_doc_gia.doc_gia[i].cmnd) == 0) {
            return 1;
        }
    }
    return 0; 
}

// g. Hàm kiểm tra năm nhuận
int nam_nhuan(int year) {
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

// h. Hàm kiểm tra ngày tháng năm hợp lệ
int kiem_tra_ngay_hop_le(const char *ngay_str) {
    int ngay, thang, nam;
    // Kiểm tra format dd/mm/yyyy
    if (sscanf(ngay_str, "%d/%d/%d", &ngay, &thang, &nam) != 3) {
        return 0; 
    }    
    // Kiểm tra năm
    if (nam < 1900 || nam > 2100) {
        return 0;
    } 
    // Kiểm tra tháng
    if (thang < 1 || thang > 12) {
        return 0;
    }    
    // Số ngày của mỗi tháng
    int ngay_trong_thang[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};    
    // Nếu là năm nhuận, tháng 2 có 29 ngày
    if (nam_nhuan(nam)) {
        ngay_trong_thang[2] = 29;
    }    
    // Kiểm tra ngày hợp lệ
    if (ngay < 1 || ngay > ngay_trong_thang[thang]) {
        return 0;
    }
    return 1; 
}

// i. Hàm xóa newline sau khi gọi fgets
void strip_newline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n')
        s[len - 1] = '\0';
}

// k. Hàm in thông tin độc giả
void in_thong_tin_doc_gia(struct DocGia *dg) {

    printf("\n* Độc giả ID %d\n", dg->id_doc_gia);
    printf("  Họ tên: %s\n", dg->ho_ten);
    printf("  CMND: %s\n", dg->cmnd);
    printf("  Ngày sinh: %s\n", dg->ngay_sinh);
    printf("  Giới tính: %s\n", dg->gioi_tinh);
    printf("  Email: %s\n", dg->email);
    printf("  Địa chỉ: %s\n", dg->dia_chi);
    printf("  Ngày lập thẻ: %02d/%02d/%04d\n",
        dg->ngay_lap_the.ngay,
        dg->ngay_lap_the.thang,
        dg->ngay_lap_the.nam);
    printf("  Ngày hết hạn thẻ: %02d/%02d/%04d\n",
        dg->ngay_het_han_the.ngay,
        dg->ngay_het_han_the.thang,
        dg->ngay_het_han_the.nam);
}


// CÁC HÀM CHÍNH
// 1b. Hàm thêm độc giả
void them_doc_gia() {
    if (ds_doc_gia.tong_so_doc_gia >= MAX_USERS) {
    printf("  Đã đạt số lượng độc giả tối đa (%d).\n", MAX_USERS);
    return;
    }

    // Mã độc giả
    int ma_doc_gia = ds_doc_gia.tong_so_doc_gia + 1;
    printf("\n  * Mã độc giả của bạn là: %d \n",ma_doc_gia);

    // ID độc giả
    ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].id_doc_gia = ma_doc_gia;

    // Thêm thông tin độc giả vào danh sách
    printf("  --Vui lòng nhập thông tin của bạn:-- \n");

    // Họ tên
    printf("  Nhập họ tên: "); 
    fgets(ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].ho_ten,sizeof(ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].ho_ten),stdin); 
    strip_newline(ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].ho_ten);

    // CMND
    char cmnd_temp[MAX_LEN];
    while (1) {
        printf("  Nhập CMND (12 số): "); 
        fgets(cmnd_temp,sizeof(cmnd_temp),stdin);
        strip_newline(cmnd_temp);

        // Kiểm tra CMND 12 số
        if (!kiem_tra_cmnd_hop_le(cmnd_temp)) {
            printf("  >> CMND không hợp lệ! CMND phải đủ 12 chữ số.\n");
            continue;
        }
        // Kiểm tra CMND trùng
        if (kiem_tra_cmnd_trung(cmnd_temp, -1)) {
            printf("  >> CMND đã tồn tại trong hệ thống! Vui lòng nhập CMND khác!\n");
            continue;
        }
        strcpy(ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].cmnd, cmnd_temp);
        break;
    } 

    // Ngày tháng năm sinh
    char ngay_sinh_temp[MAX_LEN];
    while (1) {
        printf("  Nhập ngày tháng năm sinh (dd/mm/yyyy): ");
        fgets(ngay_sinh_temp,sizeof(ngay_sinh_temp),stdin); 
        strip_newline(ngay_sinh_temp);

        // Nếu người dùng chỉ nhấn ENTER → bỏ qua, yêu cầu nhập lại nhưng KHÔNG báo lỗi
        if (strlen(ngay_sinh_temp) == 0) {
            printf("  >> Bạn chưa nhập gì. Vui lòng nhập ngày (dd/mm/yyyy).\n");
            continue;
        }

        if (!kiem_tra_ngay_hop_le(ngay_sinh_temp)) {
            printf("  >> Ngày sinh không hợp lệ! Vui lòng nhập đúng định dạng dd/mm/yyyy.\n");
            continue;
        }
        strcpy(ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].ngay_sinh, ngay_sinh_temp);
        break;
    }  

    // Giới tính
    while(1){
        printf("  Nhập giới tính (Nhập 1.Nam , 2.Nữ , 3. Khác): ");
        int chon_gioi_tinh;
        scanf("%d", &chon_gioi_tinh);  
    
        if (chon_gioi_tinh == 1){
            strcpy(ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].gioi_tinh, "Nam");
        } else if (chon_gioi_tinh == 2){
            strcpy(ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].gioi_tinh, "Nữ");
        } else if (chon_gioi_tinh == 3){
            strcpy(ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].gioi_tinh, "Khác");
        } else {
            printf("Nhập không đúng, vui lòng nhập lại!\n");
            continue;
        }
        break;
    }
    while (getchar() != '\n');   // clear buffer

    // Email
    printf("  Nhập email: ");
    fgets(ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].email,sizeof(ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].email),stdin); 
    strip_newline(ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].email);
    
    // Địa chỉ
    printf("  Nhập địa chỉ: ");  
    fgets(ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].dia_chi,sizeof(ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].dia_chi),stdin); 
    strip_newline(ds_doc_gia.doc_gia[ds_doc_gia.tong_so_doc_gia].dia_chi);

    // Ngày lập thẻ 
    ngay_lap(ds_doc_gia.tong_so_doc_gia);

    // Ngày hết hạn
    ngay_het_han(ds_doc_gia.tong_so_doc_gia);

    ds_doc_gia.tong_so_doc_gia++;
    printf("  -> Độc giả đã được thêm thành công\n");

    luu_danh_sach_doc_gia("danh_sach_doc_gia.txt");  // Lưu danh sách độc giả vào file
//     remove_buffer();
}

// 1a. Hàm hiển thị danh sách độc giả
void danh_sach_doc_gia() {

    // Đọc lại danh sách từ file
    doc_danh_sach_doc_gia("danh_sach_doc_gia.txt");

    if (ds_doc_gia.tong_so_doc_gia == 0) {
        printf("  => Không có độc giả nào trong thư viện.\n");
        return;
    }

    printf("\n=== Danh sách độc giả (đọc từ file) ===\n");
    printf("Số lượng độc giả hiện tại: %d\n", ds_doc_gia.tong_so_doc_gia);

    for (int i = 0; i < ds_doc_gia.tong_so_doc_gia; i++) {

        struct DocGia *dg = &ds_doc_gia.doc_gia[i];

        printf("\n* Độc giả thứ %d (ID: %d)\n", i + 1, dg->id_doc_gia);
        printf("  Họ tên: %s\n",        dg->ho_ten);
        printf("  CMND: %s\n",          dg->cmnd);
        printf("  Ngày sinh: %s\n",     dg->ngay_sinh);
        printf("  Giới tính: %s\n",     dg->gioi_tinh);
        printf("  Email: %s\n",         dg->email);
        printf("  Địa chỉ: %s\n",       dg->dia_chi);

        printf("  Ngày lập thẻ: %02d/%02d/%04d\n",
            dg->ngay_lap_the.ngay,
            dg->ngay_lap_the.thang,
            dg->ngay_lap_the.nam
        );

        printf("  Ngày hết hạn thẻ: %02d/%02d/%04d\n",
            dg->ngay_het_han_the.ngay,
            dg->ngay_het_han_the.thang,
            dg->ngay_het_han_the.nam
        );
    }
    remove_buffer();
}

// 1c. Hàm chỉnh sửa thông tin một độc giả
void chinh_sua_doc_gia(int id) {
    // Đọc dữ liệu hiện có từ file
    doc_danh_sach_doc_gia("danh_sach_doc_gia.txt");

    int found = 0;
    for (int i = 0; i < ds_doc_gia.tong_so_doc_gia; i++) {
        struct DocGia *dg = &ds_doc_gia.doc_gia[i];

        if (id == ds_doc_gia.doc_gia[i].id_doc_gia) {  
            found = 1;        

            // Cập nhật thông tin độc giả đang hoạt động
            printf("  == Bạn đang thực hiện chỉnh sửa thông tin của độc giả %d ==\n",id);
            printf("  Họ tên hiện tại: %s\n", dg->ho_ten);
            printf("  CMND hiện tại: %s\n", dg->cmnd);
            printf("  Ngày sinh hiện tại: %s\n", dg->ngay_sinh);
            printf("  Giới tính hiện tại: %s\n", dg->gioi_tinh);
            printf("  Email hiện tại: %s\n", dg->email);
            printf("  Địa chỉ hiện tại: %s\n", dg->dia_chi);
            printf("  Ngày lập thẻ: %02d/%02d/%04d\n",
                dg->ngay_lap_the.ngay,
                dg->ngay_lap_the.thang,
                dg->ngay_lap_the.nam
            );
            printf("  Ngày hết hạn thẻ: %02d/%02d/%04d\n",
                dg->ngay_het_han_the.ngay,
                dg->ngay_het_han_the.thang,
                dg->ngay_het_han_the.nam
            );    

            // Chỉnh sửa thông tin
            printf("  Nhập thông tin bạn muốn chỉnh sửa:\n");
            char buffer[MAX_LEN];

            // Họ tên
            printf("\nNhập họ tên mới (Nhấn ENTER để giữ nguyên): ");
            fgets(buffer, sizeof(buffer), stdin);
            strip_newline(buffer);
            if (strlen(buffer) > 0)
                strcpy(dg->ho_ten, buffer);

            // CMND
            while (1) {
                printf("Nhập CMND mới (12 số) (ENTER để giữ nguyên): ");
                fgets(buffer, sizeof(buffer), stdin);
                strip_newline(buffer);
                if (strlen(buffer) == 0) break;

                if (!kiem_tra_cmnd_hop_le(buffer)) {
                    printf("  >> CMND không hợp lệ! CMND phải có đúng 12 chữ số.\n");
                    continue;
                }
                strcpy(dg->cmnd, buffer);
                break;
            }

            // Ngày sinh
            while (1) {
                printf("Nhập ngày sinh mới (dd/mm/yyyy) (ENTER để giữ nguyên): ");
                fgets(buffer, sizeof(buffer), stdin);
                strip_newline(buffer);
                if (strlen(buffer) == 0) break;

                if (!kiem_tra_ngay_hop_le(buffer)) {
                    printf("  >> Ngày sinh không hợp lệ! Vui lòng nhập đúng định dạng dd/mm/yyyy.\n");
                    continue;
                }
                strcpy(dg->ngay_sinh, buffer);
                break;
            }  

            // Giới tính
            printf("Nhập giới tính mới (1.Nam  2.Nữ  3.Khác) (0 giữ nguyên): ");
            int chon_gt;
            scanf("%d", &chon_gt);
            while (getchar() != '\n'); // clear buffer

            if (chon_gt == 1) strcpy(dg->gioi_tinh, "Nam");
            else if (chon_gt == 2) strcpy(dg->gioi_tinh, "Nữ");
            else if (chon_gt == 3) strcpy(dg->gioi_tinh, "Khác");

            // Email
            printf("Nhập email mới (ENTER để giữ nguyên): ");
            fgets(buffer, sizeof(buffer), stdin);
            strip_newline(buffer);
            if (strlen(buffer) > 0)
                strcpy(dg->email, buffer);

            // Địa chỉ
            printf("Nhập địa chỉ mới (ENTER để giữ nguyên): ");
            fgets(buffer, sizeof(buffer), stdin);
            strip_newline(buffer);
            if (strlen(buffer) > 0)
                strcpy(dg->dia_chi, buffer);

            // Ngày lập thẻ và hết hạn không được chỉnh sửa
            printf("  Ngày lập thẻ và Ngày hết hạn không thể thay đổi!\n");

            printf("-> Thông tin độc giả đã được cập nhật!\n");
            
            // 2. LƯU LẠI FILE SAU CHỌN SỬA
            luu_danh_sach_doc_gia("danh_sach_doc_gia.txt");

            return;
            }
        }
    if (!found) {
        printf("-> Không tìm thấy độc giả nào có mã ID %d.\n", id);
    }
    remove_buffer();
}

// 1d. Hàm xóa thông tin một độc giả
void xoa_doc_gia(int id) {

    doc_danh_sach_doc_gia("danh_sach_doc_gia.txt");
    int found = -1;

    for (int i = 0; i < ds_doc_gia.tong_so_doc_gia; i++) {
        struct DocGia *dg = &ds_doc_gia.doc_gia[i];

        if (dg->id_doc_gia == id) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("-> Không tìm thấy độc giả nào có ID %d.\n", id);
        return;
    }

    for (int i = found; i < ds_doc_gia.tong_so_doc_gia - 1; i++) {
        ds_doc_gia.doc_gia[i] = ds_doc_gia.doc_gia[i + 1];
    }

    ds_doc_gia.tong_so_doc_gia--;

    printf("-> Đã xóa thông tin độc giả ID %d.\n", id);
    luu_danh_sach_doc_gia("danh_sach_doc_gia.txt");
}

// 1e. Hàm tìm kiếm độc giả theo CMND
void tim_kiem_theo_cmnd(const char *cmnd_can_tim) {

    // Kiểm tra CMND nhập vào
    if (!kiem_tra_cmnd_hop_le((char *)cmnd_can_tim)) {
        printf("  >> CMND không hợp lệ! Phải đủ 12 chữ số.\n");
        return;
    }

    // Đọc danh sách từ file
    doc_danh_sach_doc_gia("danh_sach_doc_gia.txt");

    int found = 0;

    for (int i = 0; i < ds_doc_gia.tong_so_doc_gia; i++) {

        struct DocGia *dg = &ds_doc_gia.doc_gia[i];

        // Bỏ qua độc giả đã xóa thông tin
        if (dg->ho_ten[0] == '\0')
        {
            continue;
        }

        // So khớp CMND
        if (strcmp(cmnd_can_tim, dg->cmnd) == 0) {

            printf("\n=== TÌM THẤY ĐỘC GIẢ ===\n");
            in_thong_tin_doc_gia(dg);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("-> Không tìm thấy độc giả nào có CMND: %s.\n", cmnd_can_tim);
    }
    remove_buffer();
}

// 1f. Hàm tìm kiếm độc giả theo họ tên
void tim_kiem_theo_ten_doc_gia(const char *ten_can_tim) {

    // 1. Đọc danh sách từ file text
    doc_danh_sach_doc_gia("danh_sach_doc_gia.txt");

    int found = 0;

    for (int i = 0; i < ds_doc_gia.tong_so_doc_gia; i++) {

        struct DocGia *dg = &ds_doc_gia.doc_gia[i];

        // 3. So khớp theo chuỗi con
        if (strstr(dg->ho_ten, ten_can_tim) != NULL) {

            if (!found)
                printf("\n=== TÌM THẤY ĐỘC GIẢ ===\n");
                in_thong_tin_doc_gia(dg);
            found = 1;
        }
    }

    if (!found) {
        printf("\n-> Không tìm thấy độc giả nào có tên chứa: \"%s\".\n", ten_can_tim);
    }
    remove_buffer();
}


// 1. Hàm menu quản lý độc giả
void quan_ly_doc_gia() {
    int chon;
    int id;
    char cmnd[100];
    char ho_ten[100];
    printf("\n===== MENU ĐỘC GIẢ =====\n");
    printf("1. Thêm độc giả\n");
    printf("2. Xem danh sách độc giả\n");
    printf("3. Chỉnh sửa thông tin độc giả\n");
    printf("4. Xóa thông tin độc giả\n");
    printf("5. Tìm kiếm thông tin độc giả theo CMND\n");
    printf("6. Tìm kiếm thông tin độc giả theo tên\n");
    printf("0. Quay lại\n");

    if (!read_int_safe("Chọn chức năng: ", &chon)) {
        printf("  -> Nhập không hợp lệ!\n");
        return;
    }
    
    switch(chon) {
        case 1:
            them_doc_gia();  // Hàm thêm độc giả            
            break;
        case 2:
            danh_sach_doc_gia();  // Hàm in danh sách độc giả
            break;
        case 3:
            printf("\n  Nhập ID độc giả muốn chỉnh sửa: ");
            scanf("%d", &id);
            chinh_sua_doc_gia(id);   // Hàm chỉnh sửa thông tin độc giả
            break;
        case 4:
            printf("\n  Nhập ID độc giả muốn xóa: ");
            scanf("%d", &id);
            xoa_doc_gia(id);   // Hàm xóa thông tin độc giả
            break;
        case 5:
            printf("\n  Nhập đầy đủ số CMND của độc giả cần tìm: ");
            fgets(cmnd,sizeof(cmnd),stdin);
            strip_newline(cmnd);
            tim_kiem_theo_cmnd(cmnd);   // Hàm tìm kiếm độc giả theo CMND
            break;
        case 6:
            printf("\n  Nhập tên độc giả cần tìm: ");
            fgets(ho_ten,sizeof(ho_ten),stdin);
            strip_newline(ho_ten);
            tim_kiem_theo_ten_doc_gia(ho_ten);   // Hàm tìm kiếm độc giả theo họ tên
            break;
        case 0:
            return;
        default:
            printf(">> Chọn không hợp lệ. Thử lại nhé!\n");
    }
}
