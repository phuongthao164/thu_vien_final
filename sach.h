// Struct sử dụng trong file sach.c
// Struct lưu thông tin sách
struct Sach{
    char isbn[200];
    char ten_sach[200];
    char tac_gia[200];
    char nha_xuat_ban[200];
    int nam_xuat_ban;
    char the_loai[200];
    double gia_sach;
    int so_quyen;
    int tong_so_quyen_goc;
};

// Struct lưu danh sách các loại sách
struct DS_Sach{
    struct Sach sach[500];
    int tong_so_sach;
};

 // Khai báo danh sách các loại sách
struct DS_Sach ds_sach;

//==========================================================================

// ========== CÁC HÀM BỔ SUNG CHO HÀM CHÍNH ==========
// 1. Hàm lưu danh sách các loại sách vào file
void luu_danh_sach_sach(const char *file_sach);

// 2. Hàm đọc danh sách các loại sách từ file
void doc_danh_sach_sach(const char *file_sach);

// 3. Hàm tìm kiếm theo ISBN
int find_index_by_isbn(char *isbn_sach);

// 4. Hàm in thông tin sách
void in_thong_tin_sach(struct Sach *sach);

//========================================================================

// ========== CÁC HÀM CHÍNH ==========
// 2. Hàm menu quản lý sách
void quan_ly_sach();

// 2a.Hàm hiển thị danh sách các loại sách
void danh_sach_sach();

// 2b. Hàm thêm sách
void them_sach();

// 2c. Hàm chỉnh sửa thông tin sách
void chinh_sua_sach(char *isbn_sach);

// 2d. Hàm xóa thông tin sách
void xoa_sach(const char *isbn_sach);

// 2e. Hàm tìm kiếm sách theo ISBN
void tim_kiem_theo_isbn(char *isbn_sach);

// 2f. Hàm tìm kiếm sách theo tên sách
void tim_kiem_theo_ten_sach(char *ten_can_tim);






