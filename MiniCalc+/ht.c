#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "ht.h"
#include <stdlib.h>



void print_internet_phone_en(InternetPhoneBill bill)
{
    char filename[64];
	snprintf(filename, sizeof(filename), "internet_phone_en%d.html", bill.facture_id); 
    FILE *in = fopen(filename, "w");

    if (in == NULL){
        printf("\033[31m[-] Error opening English invoice\033[0m\n");
        return;
    }
    fprintf(in,
"<!DOCTYPE html>\n"
"<html lang=\"en\">\n"
"<head>\n"
"<meta charset=\"UTF-8\">\n"
"<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
"<title>Internet & Telephone Bill</title>\n"
"<style>\n"
"*{box-sizing:border-box;margin:0;padding:0}\n"
"body{font-family:Arial,sans-serif;background:#e9edf3;color:#263449;padding:30px 15px}\n"
".invoice{max-width:850px;margin:auto;background:white;border-radius:12px;overflow:hidden;box-shadow:0 8px 35px rgba(20,35,60,.10)}\n"
".header{background:#18283e;color:white;padding:30px 35px;border-top:6px solid #f29b38}\n"
".header-top{display:flex;justify-content:space-between;align-items:center;gap:15px}\n"
".brand{font-size:13px;font-weight:bold;color:#f4a64d;letter-spacing:2px}\n"
".invoice-label{font-size:11px;color:#aebbd0;border:1px solid #52647b;padding:7px 12px;border-radius:4px}\n"
".header h1{font-size:27px;margin-top:23px}\n"
".header p{color:#b8c5d8;font-size:13px;margin-top:7px}\n"
".period{display:flex;justify-content:space-between;align-items:center;background:#f29b38;color:#18283e;padding:16px 35px;gap:15px}\n"
".period span{font-size:12px;font-weight:bold}.period strong{font-size:16px}\n"
".content{padding:30px 35px}.section{margin-bottom:28px}\n"
".section-title{font-size:16px;font-weight:bold;margin-bottom:15px;color:#1c3452;display:flex;align-items:center;gap:9px}\n"
".section-title:before{content:\"\";width:5px;height:19px;background:#f29b38;border-radius:3px}\n"
".services{display:grid;grid-template-columns:1fr 1fr;gap:15px}\n"
".service-card{border:1px solid #e4e9f0;border-radius:9px;padding:19px;background:#f8fafc}\n"
".service-name{color:#728096;font-size:12px;font-weight:bold;text-transform:uppercase;letter-spacing:1px}\n"
".service-card h3{font-size:19px;margin:10px 0;color:#1c3452}\n"
".price{font-size:22px;font-weight:bold;color:#ed9130}.service-card small{display:block;margin-top:5px;color:#8591a1;font-size:11px}\n"
"table{width:100%%;border-collapse:collapse;font-size:13px}\n"
"th{background:#f0f3f7;color:#52657e;text-align:left;padding:12px;font-size:12px}\n"
"td{padding:13px 12px;border-bottom:1px solid #edf0f4}tbody tr:last-child td{border-bottom:none}\n"
".value{font-weight:bold;color:#273d59}.data{direction:ltr;text-align:right}\n"
".internet-details{background:#f5f8fc;border-radius:9px;padding:18px;display:grid;grid-template-columns:1fr 1fr;gap:18px}\n"
".detail span{display:block;font-size:11px;color:#8491a3;margin-bottom:6px}\n"
".detail strong{font-size:15px;color:#243c5b}\n"
".financial{border:1px solid #e6eaf0;border-radius:9px;padding:18px 20px}\n"
".money-row{display:flex;justify-content:space-between;align-items:center;gap:15px;padding:12px 0;border-bottom:1px solid #edf0f4;font-size:13px}\n"
".money-row:last-child{border-bottom:none}.money-row span{color:#65758a}\n"
".money-row strong{color:#293f5c;direction:ltr;white-space:nowrap}\n"
".money-row.subtotal{background:#f0f4f9;margin:8px -10px;padding:13px 10px;border-radius:5px}\n"
".money-row.subtotal span,.money-row.subtotal strong{font-weight:bold;color:#1d3b60}\n"
".total{background:#18283e;color:white;padding:24px;margin-top:20px;border-radius:9px;display:flex;justify-content:space-between;align-items:center;gap:15px}\n"
".total span{font-size:14px;font-weight:bold}.total strong{font-size:27px;color:#ffb75e;direction:ltr}\n"
".footer{background:#f3f5f8;padding:20px;text-align:center;font-size:11px;color:#8491a1}\n"
".actions{max-width:850px;margin:20px auto;display:flex;justify-content:flex-end}\n"
".print-btn{background:#f29b38;color:#18283e;border:0;border-radius:6px;padding:12px 22px;font-size:13px;font-weight:bold;cursor:pointer}\n"
"@media(max-width:600px){body{padding:10px 7px}.header{padding:23px 18px}.header h1{font-size:22px}.period{padding:14px 18px}.content{padding:22px 15px}.services{grid-template-columns:1fr}.internet-details{grid-template-columns:1fr 1fr;gap:15px}table{font-size:11px}th,td{padding:11px 7px}.financial{padding:12px}.money-row{font-size:11px}.total{padding:18px 14px}.total strong{font-size:22px}}\n"
"@media print{body{padding:0;background:white}.invoice{box-shadow:none;max-width:100%%}.actions{display:none}.header,.period,.total{print-color-adjust:exact;-webkit-print-color-adjust:exact}}\n"
"</style>\n"
"</head>\n"
"<body>\n"
"<div class=\"invoice\">\n"
"<header class=\"header\">\n"
"<div class=\"header-top\"><div class=\"brand\">TELECOM SERVICES</div><div class=\"invoice-label\">MONTHLY INVOICE</div></div>\n"
"<h1>Internet & Telephone Bill</h1>\n"
"<p>Communication Services Billing Statement</p>\n"
"</header>\n"
"<div class=\"period\"><span>BILLING PERIOD</span><strong>%d</strong></div>\n"
"<main class=\"content\">\n"
"<section class=\"section\">\n"
"<h2 class=\"section-title\">Subscribed Services</h2>\n"
"<div class=\"services\">\n"
"<div class=\"service-card\"><div class=\"service-name\">Telephone Service</div><h3>%s</h3><div class=\"price\">%d DA</div><small>Amount excluding VAT</small></div>\n"
"<div class=\"service-card\"><div class=\"service-name\">Internet Service</div><h3>%s</h3><div class=\"price\">%d DA</div><small>Amount excluding VAT</small></div>\n"
"</div></section>\n"
"<section class=\"section\">\n"
"<h2 class=\"section-title\">Telephone Usage Details</h2>\n"
"<table><thead><tr><th>Call Category</th><th>Duration (Minutes)</th></tr></thead><tbody>\n"
"<tr><td>Local Calls</td><td class=\"value data\">%d</td></tr>\n"
"<tr><td>International Calls</td><td class=\"value data\">%d</td></tr>\n"
"<tr><td>Favorite Number Calls</td><td class=\"value data\">%d</td></tr>\n"
"<tr><td>Same-Network Calls</td><td class=\"value data\">%d</td></tr>\n"
"</tbody></table></section>\n"
"<section class=\"section\">\n"
"<h2 class=\"section-title\">Internet Subscription Details</h2>\n"
"<div class=\"internet-details\">\n"
"<div class=\"detail\"><span>Connection Speed</span><strong>%d</strong></div>\n"
"<div class=\"detail\"><span>Additional Months</span><strong>%d</strong></div>\n"
"<div class=\"detail\"><span>Rollover Months</span><strong>—</strong></div>\n"
"<div class=\"detail\"><span>Previous Billing Period</span><strong>—</strong></div>\n"
"</div></section>\n"
"<section class=\"section\">\n"
"<h2 class=\"section-title\">Payment Summary</h2>\n"
"<div class=\"financial\">\n"
"<div class=\"money-row\"><span>Telephone Amount (Excl. VAT)</span><strong>%d DA</strong></div>\n"
"<div class=\"money-row\"><span>Internet Amount (Excl. VAT)</span><strong>%d DA</strong></div>\n"
"<div class=\"money-row\"><span>Telephone VAT</span><strong>%d DA</strong></div>\n"
"<div class=\"money-row\"><span>Internet VAT</span><strong>%d DA</strong></div>\n"
"<div class=\"money-row subtotal\"><span>Total Before Tax</span><strong>%d DA</strong></div>\n"
"</div>\n"
"<div class=\"total\"><span>TOTAL AMOUNT TO PAY</span><strong>%d DA</strong></div>\n"
"</section></main>\n"
"<footer class=\"footer\">TELECOM SERVICES · Monthly Billing Statement<br><br>Thank you for choosing our services.</footer>\n"
"</div>\n"
"<div class=\"actions\"><button class=\"print-btn\" onclick=\"window.print()\">Print / Save as PDF</button></div>\n"
"</body></html>\n",

        bill.phone_months,
        bill.phone_type,
        bill.phone_price,
        bill.internet_type,
        bill.internet_price,
        bill.local_minutes,
        bill.international_minutes,
        bill.favorite_minutes,
        bill.same_type_minutes,
        bill.connection_speed,
        bill.internet_months,
        bill.phone_price,
        bill.internet_price,
        bill.phone_tva,
        bill.internet_tva,
        bill.total_price,
        bill.total_price_tva
    );

    if (ferror(in)) {
        printf("\033[31m[-] Error writing English invoice\033[0m\n");
    }

    if (fclose(in) == EOF) {
        printf("\033[31m[-] Error closing English invoice\033[0m\n");
    }
	char open_command[100] = "start ";
	strcat(open_command, filename);
    fclose(in);
    system(filename);
	printf("\033[32m[+] English invoice saved successfully as %s\033[0m\n", filename);

    
}


void print_internet_phone_ar(InternetPhoneBill bill)
{
    char filename[64];
	snprintf(filename, sizeof(filename), "elec_gaz_bill_ar_%d.html", bill.facture_id); 

    FILE *intr = fopen(filename, "w");

    if (intr == NULL){
        printf("\033[31m[-] Error opening Arabic invoice\033[0m\n");
        return;
    }
        

    fprintf(intr,
"<!DOCTYPE html>\n"
"<html lang=\"ar\" dir=\"rtl\">\n"
"<head>\n"
"<meta charset=\"UTF-8\">\n"
"<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
"<title>فاتورة الهاتف والإنترنت</title>\n"
"<link rel=\"preconnect\" href=\"https://fonts.googleapis.com\">\n"
"<link rel=\"preconnect\" href=\"https://fonts.gstatic.com\" crossorigin>\n"
"<link href=\"https://fonts.googleapis.com/css2?family=Tajawal:wght@400;500;600;700;800&display=swap\" rel=\"stylesheet\">\n"
"<style>\n"
"*{box-sizing:border-box;margin:0;padding:0}\n"
"body{font-family:'Tajawal',Tahoma,Arial,sans-serif;background:#e9edf3;color:#263449;padding:30px 15px;direction:rtl}\n"
".invoice{max-width:850px;margin:auto;background:white;border-radius:12px;overflow:hidden;box-shadow:0 8px 35px rgba(20,35,60,.10)}\n"
".header{background:#18283e;color:white;padding:30px 35px;border-top:6px solid #f29b38}\n"
".header-top{display:flex;justify-content:space-between;align-items:center;gap:15px}\n"
".brand{font-size:14px;font-weight:800;color:#f4a64d;letter-spacing:1px}\n"
".invoice-label{font-size:11px;color:#aebbd0;border:1px solid #52647b;padding:7px 12px;border-radius:4px}\n"
".header h1{font-size:28px;font-weight:800;margin-top:23px}\n"
".header p{color:#b8c5d8;font-size:14px;margin-top:7px}\n"
".period{display:flex;justify-content:space-between;align-items:center;background:#f29b38;color:#18283e;padding:16px 35px;gap:15px}\n"
".period span{font-size:13px;font-weight:700}.period strong{font-size:17px}\n"
".content{padding:30px 35px}.section{margin-bottom:28px}\n"
".section-title{font-size:18px;font-weight:800;margin-bottom:15px;color:#1c3452;display:flex;align-items:center;gap:9px}\n"
".section-title:before{content:\"\";width:5px;height:21px;background:#f29b38;border-radius:3px}\n"
".services{display:grid;grid-template-columns:1fr 1fr;gap:15px}\n"
".service-card{border:1px solid #e4e9f0;border-radius:9px;padding:19px;background:#f8fafc}\n"
".service-name{color:#728096;font-size:12px;font-weight:700}\n"
".service-card h3{font-size:20px;margin:10px 0;color:#1c3452}\n"
".price{font-size:23px;font-weight:800;color:#ed9130;direction:ltr;text-align:right}\n"
".service-card small{display:block;margin-top:5px;color:#8591a1;font-size:12px}\n"
"table{width:100%%;border-collapse:collapse;font-size:14px}\n"
"th{background:#f0f3f7;color:#52657e;text-align:right;padding:12px;font-size:13px;font-weight:700}\n"
"td{padding:13px 12px;border-bottom:1px solid #edf0f4}tbody tr:last-child td{border-bottom:none}\n"
".value{font-weight:700;color:#273d59}.data{direction:ltr;text-align:right}\n"
".internet-details{background:#f5f8fc;border-radius:9px;padding:18px;display:grid;grid-template-columns:1fr 1fr;gap:18px}\n"
".detail span{display:block;font-size:12px;color:#8491a3;margin-bottom:6px}\n"
".detail strong{font-size:16px;color:#243c5b}\n"
".financial{border:1px solid #e6eaf0;border-radius:9px;padding:18px 20px}\n"
".money-row{display:flex;justify-content:space-between;align-items:center;gap:15px;padding:12px 0;border-bottom:1px solid #edf0f4;font-size:14px}\n"
".money-row:last-child{border-bottom:none}.money-row span{color:#65758a}\n"
".money-row strong{color:#293f5c;direction:ltr;white-space:nowrap}\n"
".money-row.subtotal{background:#f0f4f9;margin:8px -10px;padding:13px 10px;border-radius:5px}\n"
".money-row.subtotal span,.money-row.subtotal strong{font-weight:800;color:#1d3b60}\n"
".total{background:#18283e;color:white;padding:24px;margin-top:20px;border-radius:9px;display:flex;justify-content:space-between;align-items:center;gap:15px}\n"
".total span{font-size:15px;font-weight:800}.total strong{font-size:28px;color:#ffb75e;direction:ltr}\n"
".footer{background:#f3f5f8;padding:20px;text-align:center;font-size:12px;color:#8491a1}\n"
".actions{max-width:850px;margin:20px auto;display:flex;justify-content:flex-start}\n"
".print-btn{background:#f29b38;color:#18283e;border:0;border-radius:6px;padding:12px 22px;font-family:inherit;font-size:14px;font-weight:800;cursor:pointer}\n"
"@media(max-width:600px){body{padding:10px 7px}.header{padding:23px 18px}.header h1{font-size:23px}.period{padding:14px 18px}.content{padding:22px 15px}.services{grid-template-columns:1fr}.internet-details{grid-template-columns:1fr 1fr;gap:15px}table{font-size:12px}th,td{padding:11px 7px}.section-title{font-size:16px}.financial{padding:12px}.money-row{font-size:12px}.total{padding:18px 14px}.total strong{font-size:22px}}\n"
"@media print{body{padding:0;background:white}.invoice{box-shadow:none;max-width:100%%}.actions{display:none}.header,.period,.total{print-color-adjust:exact;-webkit-print-color-adjust:exact}}\n"
"</style>\n"
"</head>\n"
"<body>\n"
"<div class=\"invoice\">\n"
"<header class=\"header\">\n"
"<div class=\"header-top\"><div class=\"brand\">خدمات الاتصالات</div><div class=\"invoice-label\">فاتورة شهرية</div></div>\n"
"<h1>فاتورة الهاتف والإنترنت</h1>\n"
"<p>كشف حساب خدمات الاتصالات</p>\n"
"</header>\n"
"<div class=\"period\"><span>فترة الفوترة</span><strong>%d</strong></div>\n"
"<main class=\"content\">\n"
"<section class=\"section\">\n"
"<h2 class=\"section-title\">الاشتراكات والخدمات</h2>\n"
"<div class=\"services\">\n"
"<div class=\"service-card\"><div class=\"service-name\">خدمة الهاتف</div><h3>%s</h3><div class=\"price\">%d دج</div><small>المبلغ دون احتساب الرسوم</small></div>\n"
"<div class=\"service-card\"><div class=\"service-name\">خدمة الإنترنت</div><h3>%s</h3><div class=\"price\">%d دج</div><small>المبلغ دون احتساب الرسوم</small></div>\n"
"</div></section>\n"
"<section class=\"section\">\n"
"<h2 class=\"section-title\">تفاصيل استهلاك الهاتف</h2>\n"
"<table><thead><tr><th>نوع المكالمات</th><th>المدة (بالدقائق)</th></tr></thead><tbody>\n"
"<tr><td>المكالمات المحلية</td><td class=\"value data\">%d</td></tr>\n"
"<tr><td>المكالمات الدولية</td><td class=\"value data\">%d</td></tr>\n"
"<tr><td>المكالمات نحو الرقم المفضل</td><td class=\"value data\">%d</td></tr>\n"
"<tr><td>المكالمات ضمن نفس الشبكة</td><td class=\"value data\">%d</td></tr>\n"
"</tbody></table></section>\n"
"<section class=\"section\">\n"
"<h2 class=\"section-title\">تفاصيل اشتراك الإنترنت</h2>\n"
"<div class=\"internet-details\">\n"
"<div class=\"detail\"><span>سرعة الاتصال</span><strong>%d</strong></div>\n"
"<div class=\"detail\"><span>الأشهر الإضافية</span><strong>%d</strong></div>\n"
"<div class=\"detail\"><span>الأشهر المرحلة</span><strong>—</strong></div>\n"
"<div class=\"detail\"><span>فترة الفوترة السابقة</span><strong>—</strong></div>\n"
"</div></section>\n"
"<section class=\"section\">\n"
"<h2 class=\"section-title\">الملخص المالي</h2>\n"
"<div class=\"financial\">\n"
"<div class=\"money-row\"><span>مبلغ الهاتف دون الرسوم</span><strong>%d دج</strong></div>\n"
"<div class=\"money-row\"><span>مبلغ الإنترنت دون الرسوم</span><strong>%d دج</strong></div>\n"
"<div class=\"money-row\"><span>رسوم الهاتف (TVA)</span><strong>%d دج</strong></div>\n"
"<div class=\"money-row\"><span>رسوم الإنترنت (TVA)</span><strong>%d دج</strong></div>\n"
"<div class=\"money-row subtotal\"><span>المجموع قبل الرسوم</span><strong>%d دج</strong></div>\n"
"</div>\n"
"<div class=\"total\"><span>المبلغ الإجمالي الواجب دفعه</span><strong>%d دج</strong></div>\n"
"</section></main>\n"
"<footer class=\"footer\">خدمات الاتصالات · كشف الحساب الشهري<br><br>شكراً لاختياركم خدماتنا</footer>\n"
"</div>\n"
"<div class=\"actions\"><button class=\"print-btn\" onclick=\"window.print()\">طباعة الفاتورة / حفظ PDF</button></div>\n"
"</body></html>\n",

        bill.phone_months,
        bill.phone_type,
        bill.phone_price,
        bill.internet_type,
        bill.internet_price,
        bill.local_minutes,
        bill.international_minutes,
        bill.favorite_minutes,
        bill.same_type_minutes,
        bill.connection_speed,
        bill.internet_months,
        bill.phone_price,
        bill.internet_price,
        bill.phone_tva,
        bill.internet_tva,
        bill.total_price,
        bill.total_price_tva
    );

    if (ferror(intr)) {
        printf("\033[31m[-] Error writing arabic invoice\033[0m\n");
   }

    if (fclose(intr) == EOF) {
        printf("\033[31m[-] Error closing Arabic invoice\033[0m\n");
    }
	char open_command[100] = "start ";
	strcat(open_command, filename);
    fclose(intr);
    system(open_command);
	printf("\033[32m[+] Arabic invoice saved successfully as %s\033[0m\n", filename);

    
}