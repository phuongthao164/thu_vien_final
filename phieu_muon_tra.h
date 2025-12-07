// Các struct sử dụng trong file phieu_muon_tra.c
#define MAX_SACH_MUON     10
#define MAX_PHIEU         200
//Struct ngày tháng năm
// struct Date{
//     int ngay;
//     int thang;
//     int nam;
// };

// Struct lưu trữ thông tin sách trong phiếu mượn
struct SachMuon{
    char  p_ds_isbn[50];  // Biến lưu trữ các mã sách isbn của phiếu mượn
    int   p_ds_sl_sach;
    long long p_phat_tre;
    long long p_phat_mat;  // Biến lưu trữ số lượng sách mượn tương ứng với từng loại sách
};

// Struct lưu thông tin phiếu mượn
struct Phieu{   
    int   p_ma_doc_gia;
    struct Date p_ngay_muon;
    struct Date p_ngay_tra_du_kien;
    struct Date p_ngay_tra_thuc_te;
    int   p_so_luong_sach; // Biến lưu trữ tổng số lượng sách mượn trong 1 phiếu
    struct SachMuon sach_muon[MAX_SACH_MUON]; 
    long long p_tong_tien_phat;
};

// Struct lưu danh sách các phiếu mượn
struct DS_PhieuMuonTra{
    struct Phieu phieu[MAX_PHIEU];
    int tong_phieu;
};

 // Khai báo danh sách các phiếu mượn sách
struct DS_PhieuMuonTra ds_phieu;

// 3. Hàm quản lý phiếu mượn
void quan_ly_phieu();

// 3a. Hàm lập phiếu mượn
void lap_phieu_muon();

// 3b. Hàm xem danh sách phiếu mượn
void danh_sach_phieu();

// 3c. Hàm trả sách
void tra_sach();

// Hàm bổ sung
// 15. Hàm lưu danh sách phiếu vào file
void luu_danh_sach_phieu(const char *file_phieu);

// 16. Hàm đọc danh sách phiếu từ file
void doc_danh_sach_phieu(const char *file_phieu);

// 4. Hàm tính số ngày trong mỗi tháng
int ngay_trong_thang(int month, int year);

// 5. Hàm chuyển dạng "dd/mm/yyyy" sang tổng số ngày
long convert_to_days(const char *date_str);

// 6. Hàm chuyển Date sang "dd/mm/yyyy"
void date_to_str(struct Date d, char *buf);

// 8. Hàm tính ngày hiện tại
char* ngay_ht();

// 9. Hàm nhập ngày mượn
int ngay_muon(struct Date *ngay_muon);

// 11. Hàm tính ngày dự kiến trả sách
void ngay_tra_dk(int index);

// 12. Hàm kiểm tra ngày trả thực tế phải lớn hơn ngày mượn
int kiem_tra_ngay_tra_hop_le(const char *ngay_tra_thuc_te, const char *ngay_muon);

// 13. So sánh ngày trả thực tế và ngày dự kiến trả sách
long kiem_tra_tra_sach(const char *ngay_tra_thuc_te, const char *ngay_tra_du_kien);

// 14. Hàm nhập ngày trả sách thực tế
int ngay_tra_tt(struct Date *ngay_tra_tt);

// 17. Hàm tìm kiếm sách
int tim_kiem_sach_trong_bo_nho(const char *isbn, int *so_quyen, double *gia_sach);

// 18. Hàm cập nhật sách trong bộ nhớ
int cap_nhat_sach_trong_bo_nho(const char *isbn, int so_luong_muon);

// 19. Hàm cập nhật số sách khi trả
void cap_nhat_sach_khi_tra(const char *isbn, int so_luong_tra);

// 22. Hàm đọc và tìm kiếm mã độc giả trong file
int tim_kiem_doc_gia(const char *file_doc_gia, int ma_doc_gia);

