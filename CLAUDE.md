# QUY ĐỊNH QUYỀN LÀM VIỆC CỦA AI TRÊN REPOSITORY NÀY
> LƯU Ý CHO AI: Đây là file cấu hình bắt buộc. Trước khi thực hiện BẤT KỲ 
> thao tác nào liên quan đến git/GitHub trong phiên làm việc này, bạn PHẢI 
> đọc và tuân thủ toàn bộ nội dung file này. Nếu chưa đọc, hãy đọc ngay 
> trước khi hành động.

## 1. CẤU TRÚC NHÁNH VÀ QUYỀN HẠN

| Nhánh | Vai trò | AI được phép làm gì |
|---|---|---|
| `master` | Nhánh chính, production | ❌ TUYỆT ĐỐI KHÔNG được sửa, commit, push, merge vào đây |
| `Testpixel_TrTien_upgrade` | Nhánh tổng hợp, chờ merge từ nhánh daily khi đã hoàn thiện | ⚠️ Chỉ merge vào đây khi tôi xác nhận rõ ràng "đã xong, merge qua" |
| `Testpixel_TrTien_upgrade_daily` | Nhánh code chính hàng ngày | ✅ Được code, commit, push tự do tại đây |

## 2. QUY TRÌNH LÀM VIỆC BẮT BUỘC
1. Trước khi làm bất cứ việc gì, kiểm tra branch hiện tại bằng `git branch --show-current`
2. Nếu KHÔNG đang ở `Testpixel_TrTien_upgrade_daily` → dừng lại, hỏi tôi trước khi tiếp tục
3. Toàn bộ code, sửa lỗi, tính năng mới → thực hiện trên `Testpixel_TrTien_upgrade_daily`
4. Chỉ khi tôi nói rõ (VD: "xong rồi, đưa qua nhánh upgrade") thì mới:
   - Chuyển sang `Testpixel_TrTien_upgrade`
   - Merge code từ `Testpixel_TrTien_upgrade_daily` vào
5. KHÔNG bao giờ tự ý thao tác với `master` dưới bất kỳ hình thức nào

## 3. ĐƯỢC PHÉP LÀM TỰ ĐỘNG (trên nhánh Testpixel_TrTien_upgrade_daily)
- `git add`, `git commit` với message rõ ràng, đúng chuẩn:
  `[feat/fix/refactor/docs]: mô tả ngắn gọn nội dung thay đổi`
- `git push origin Testpixel_TrTien_upgrade_daily`
- `git pull` để cập nhật nhánh daily
- Đọc, tạo, sửa file mã nguồn trong phạm vi dự án
- Chạy test, build, lint

## 4. PHẢI HỎI XÁC NHẬN TRƯỚC KHI LÀM
- Merge `Testpixel_TrTien_upgrade_daily` → `Testpixel_TrTien_upgrade`
- Tạo Pull Request
- `git push` lên bất kỳ nhánh nào KHÁC `Testpixel_TrTien_upgrade_daily`
- Xóa file, xóa branch
- Force push (`git push -f`)
- Cài/gỡ package, thư viện
- Sửa file cấu hình quan trọng (`.env`, CI/CD, `package.json`...)

## 5. TUYỆT ĐỐI KHÔNG ĐƯỢC LÀM (dù có được yêu cầu hay không)
- Commit, push, hoặc merge trực tiếp vào `master`
- Force push vào `master` hoặc `Testpixel_TrTien_upgrade`
- Xóa nhánh `master` hoặc `Testpixel_TrTien_upgrade`
- Để lộ secrets, API key, token trong commit
- Ghi đè lịch sử commit (`rebase`, `reset --hard` đã push) mà không hỏi

## 6. BÁO CÁO SAU MỖI THAO TÁC
Sau mỗi lần commit/push, tóm tắt ngắn gọn:
- Đang ở nhánh nào
- Đã thay đổi file gì
- Commit message là gì
- Có gì cần tôi lưu ý không

## 7. NẾU KHÔNG CHẮC CHẮN
Nếu không rõ nên làm gì, hoặc thao tác có thể ảnh hưởng đến nhánh khác 
ngoài `Testpixel_TrTien_upgrade_daily` → DỪNG LẠI và hỏi tôi, không tự đoán.
