// Struct sử dụng trong file doc_gia.c
// Struct ngày tháng năm
struct Date{
    int ngay;
    int thang;
    int nam;
};

// Struct lưu thông tin một độc giả
struct DocGia{
    int id_doc_gia;
    char ho_ten[100];
    char cmnd[100];
    char ngay_sinh[100];
    char gioi_tinh[100];
    char email[100];
    char dia_chi[100];
    struct Date ngay_lap_the;
    struct Date ngay_het_han_the;
};

// Struct lưu danh sách độc giả
struct DS_DocGia{
    struct DocGia doc_gia[100];
    int tong_so_doc_gia;
};

 // Khai báo danh sách độc giả
struct DS_DocGia ds_doc_gia;

//==========================================================================

// ========== CÁC HÀM BỔ SUNG CHO HÀM CHÍNH ==========
// 1. Hàm lưu danh sách độc giả vào file
void luu_danh_sach_doc_gia(const char *file_doc_gia);

// 2. Hàm đọc danh sách độc giả từ file
void doc_danh_sach_doc_gia(const char *file_doc_gia);

// 3. Hàm tính ngày lập thẻ (ngày hiện tại)
void ngay_lap(int index);

// 4. Hàm tính ngày hết hạn thẻ
void ngay_het_han(int index);

// 5. Hàm xóa bộ nhớ đệm
void remove_buffer();

// 6. Hàm bổ sung chức năng chọn option menu quản lý
int read_int_safe(const char *prompt, int *out);

// 7. Hàm kiểm tra CMND đúng 12 số
int kiem_tra_cmnd_hop_le(char *cmnd_check);

// 8. Hàm kiểm tra CMND bị trùng
int kiem_tra_cmnd_trung(char *cmnd_check, int index);

// 9. Hàm kiểm tra năm nhuận
int nam_nhuan(int year);

// 10. Hàm kiểm tra ngày tháng năm hợp lệ
int kiem_tra_ngay_hop_le(const char *ngay_str);

// 11. Hàm xóa newline sau khi gọi fgets
void strip_newline(char *s);

// 12. Hàm in thông tin độc giả
void in_thong_tin_doc_gia(struct DocGia *dg);

//========================================================================

// ========== CÁC HÀM CHÍNH ==========
// 1. Hàm menu quản lý độc giả
void quan_ly_doc_gia();

// 1a. Hàm hiển thị danh sách độc giả
void danh_sach_doc_gia();

// 1b. Hàm thêm độc giả
void them_doc_gia();

// 1c. Hàm chỉnh sửa thông tin một độc giả
void chinh_sua_doc_gia(int id);

// 1d. Hàm xóa thông tin một độc giả
void xoa_doc_gia(int id);

// 1e. Hàm tìm kiếm độc giả theo CMND
void tim_kiem_theo_cmnd(const char *cmnd_can_tim);

// 1f. Hàm tìm kiếm độc giả theo họ tên
void tim_kiem_theo_ten_doc_gia(const char *ten_can_tim);