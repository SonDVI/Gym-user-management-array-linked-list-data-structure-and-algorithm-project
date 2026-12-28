#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define MAX_RECORDS 10000

typedef struct {
    char ma_ban_ghi[16];
    char ngay_ghi_nhan[16];
    char ma_co_so[16];
    char ten_co_so[64];
    char thanh_pho[32];
    char ma_quan_ly[16];
    char ten_quan_ly[64];
    char ma_khach_hang[16];
    char ten_khach_hang[64];
    char gioi_tinh_kh[16];
    int nam_sinh_kh;
    char so_dien_thoai_kh[16];
    char email_kh[100];
    char goi_tap[64];
    long long gia_goi_vnd;
    char trang_thai_the[32];
    char ma_hlv[16];
    char ten_hlv[64];
    char chuyen_mon_hlv[64];
    char bo_mon[32];
    int thoi_luong_phut;
    long long phi_pt_vnd;
    int danh_gia_kh;
} GymRecord;

void merge(GymRecord arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    //Nếu sử dụng array ở bộ nhớ Stack, việc nhập 10000 records sẽ khiến code lỗi
    //Khai báo mảng động thay cho khai báo tĩnh L(n1), R(n2), không cần khai báo ô nhớ động cho từng phần tử

    GymRecord *L, *R;
    
    L = malloc(n1 * sizeof(GymRecord));
    R = malloc(n2 * sizeof(GymRecord));
    if (L == NULL || R == NULL) {
        free(L);
        free(R);
        fprintf(stderr, "Memory allocation failed during merge.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];

    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (L[i].gia_goi_vnd <= R[j].gia_goi_vnd)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];

    free(L);
    free(R);
}

void mergeSort(GymRecord arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}
int main(void) {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    FILE *file;

    file = fopen("file_2.csv", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    

    GymRecord *records;

    records = malloc(MAX_RECORDS * sizeof(GymRecord));

    if (records == NULL) {
        printf("Memory allocation failed.\n");
        fclose(file);
        return 1;
    }

    // Bo qua dong header
    fscanf(file, "%*[^\n]\n");

    int read;
    int i = 0;

    do {

        read = fscanf(
            file,
            " %15[^,],%15[^,],%15[^,],%63[^,],%31[^,],%15[^,],%63[^,],%15[^,],%63[^,],%15[^,],%d,%15[^,],%99[^,],%63[^,],%lld,%31[^,],%15[^,],%63[^,],%63[^,],%31[^,],%d,%lld,%d",
            
            records[i].ma_ban_ghi,
            records[i].ngay_ghi_nhan,
            records[i].ma_co_so,
            records[i].ten_co_so,
            records[i].thanh_pho,
            records[i].ma_quan_ly,
            records[i].ten_quan_ly,
            records[i].ma_khach_hang,
            records[i].ten_khach_hang,
            records[i].gioi_tinh_kh,
            &records[i].nam_sinh_kh,
            records[i].so_dien_thoai_kh,
            records[i].email_kh,
            records[i].goi_tap,
            &records[i].gia_goi_vnd,
            records[i].trang_thai_the,
            records[i].ma_hlv,
            records[i].ten_hlv,
            records[i].chuyen_mon_hlv,
            records[i].bo_mon,
            &records[i].thoi_luong_phut,
            &records[i].phi_pt_vnd,
            &records[i].danh_gia_kh
        );

        if (read == 23) {
            i++;
        }

        if (read != 23 && read != EOF) {
            printf("File format incorrect.\n");
            fclose(file);
            free(records);
            return 1;
        }

        if (ferror(file)) {
            printf("Error reading file.\n");
            fclose(file);
            free(records);
            return 1;
        }

    } while (!feof(file) && i < MAX_RECORDS);

    

    fclose(file);

    mergeSort(records, 0, i - 1);

    printf("\n%d records read.\n\n", i);

    for (int j = 0; j < i; j++) {

        printf(
            "%s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %d | %s | %s | %s | %lld | %s | %s | %s | %s | %s | %d | %lld | %d\n",

            records[j].ma_ban_ghi,
            records[j].ngay_ghi_nhan,
            records[j].ma_co_so,
            records[j].ten_co_so,
            records[j].thanh_pho,
            records[j].ma_quan_ly,
            records[j].ten_quan_ly,
            records[j].ma_khach_hang,
            records[j].ten_khach_hang,
            records[j].gioi_tinh_kh,
            records[j].nam_sinh_kh,
            records[j].so_dien_thoai_kh,
            records[j].email_kh,
            records[j].goi_tap,
            records[j].gia_goi_vnd,
            records[j].trang_thai_the,
            records[j].ma_hlv,
            records[j].ten_hlv,
            records[j].chuyen_mon_hlv,
            records[j].bo_mon,
            records[j].thoi_luong_phut,
            records[j].phi_pt_vnd,
            records[j].danh_gia_kh
        );
    }
    
    free(records);

    return 0;
}
