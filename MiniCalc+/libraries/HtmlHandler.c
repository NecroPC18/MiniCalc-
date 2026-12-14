#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <BillTypes.h>

void print_elec_gaz_en(ElecGazBill bill)
{
    char filename[64];
	snprintf(filename, sizeof(filename), "elec_gaz_bill_en_%d.html", bill.facture_id); // Create a unique filename for the English invoice based on the bill_id
    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("\033[31m[-] Error opening English invoice\033[0m\n");
        return;
    }
    long long elec_consumption =
        (long long)bill.new_elec_index - bill.old_elec_index;

    long long gaz_consumption =
        (long long)bill.new_gaz_index - bill.old_gaz_index;

    fprintf(fp,
        "<!DOCTYPE html>\n"
        "<html lang=\"en\">\n"
        "<head>\n"
        "<meta charset=\"UTF-8\">\n"
        "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
        "<title>Electricity & Gas Invoice</title>\n"

        "<style>\n"
        "*{box-sizing:border-box;margin:0;padding:0;}\n"
        "body{font-family:Arial,Helvetica,sans-serif;background:#eef2f7;color:#263449;padding:35px 15px;}\n"
        ".invoice{max-width:850px;margin:auto;background:white;border-radius:14px;overflow:hidden;box-shadow:0 8px 30px rgba(25,45,75,0.09);}\n"
        ".header{background:#172d4d;color:white;padding:30px 35px;position:relative;}\n"
        ".header h1{font-size:25px;margin-bottom:9px;letter-spacing:0.3px;}\n"
        ".header p{color:#c4d1e3;font-size:13px;}\n"
        ".header .tag{display:inline-block;margin-top:18px;padding:7px 13px;background:#294b70;color:#dceaff;border-radius:5px;font-size:12px;}\n"
        ".content{padding:30px 35px;}\n"
        ".section{margin-bottom:30px;}\n"
        ".section-title{font-size:16px;font-weight:bold;color:#203b60;margin-bottom:14px;padding-bottom:10px;border-bottom:2px solid #e8edf3;}\n"
        ".info-grid{display:grid;grid-template-columns:1fr 1fr 1fr;gap:12px;margin-bottom:28px;}\n"
        ".info-card{background:#f5f8fc;border:1px solid #e9eef5;border-radius:8px;padding:14px;}\n"
        ".info-card span{display:block;font-size:11px;color:#7b899b;margin-bottom:7px;}\n"
        ".info-card strong{font-size:14px;color:#243d60;}\n"
        "table{width:100%%;border-collapse:collapse;font-size:13px;}\n"
        "thead{background:#edf2f8;color:#304968;}\n"
        "th{padding:13px 12px;text-align:left;font-weight:bold;}\n"
        "td{padding:13px 12px;border-bottom:1px solid #edf0f4;}\n"
        "tbody tr:last-child td{border-bottom:none;}\n"
        "tbody tr:hover{background:#f8fafc;}\n"
        ".number{font-weight:600;color:#344b68;}\n"
        ".consumption{display:inline-block;padding:5px 10px;border-radius:5px;background:#e6f5ed;color:#218454;font-weight:bold;}\n"
        ".amounts{background:#f8fafd;border:1px solid #e9eef5;border-radius:9px;padding:18px 20px;}\n"
        ".amount-row{display:flex;justify-content:space-between;align-items:center;padding:9px 0;font-size:13px;border-bottom:1px solid #edf0f4;gap:15px;}\n"
        ".amount-row:last-child{border-bottom:none;}\n"
        ".amount-row span:first-child{color:#617087;}\n"
        ".amount-row strong{color:#293f5c;white-space:nowrap;}\n"
        ".amount-row.subtotal{background:#eaf0f7;margin:8px -10px;padding:12px 10px;border-radius:5px;}\n"
        ".amount-row.subtotal span,.amount-row.subtotal strong{color:#1d3b60;font-weight:bold;}\n"
        ".total-box{margin-top:22px;padding:22px;border-radius:10px;background:#172d4d;color:white;display:flex;justify-content:space-between;align-items:center;gap:15px;}\n"
        ".total-box span{font-size:15px;font-weight:bold;}\n"
        ".total-box strong{font-size:27px;color:#7fe0b0;}\n"
        ".footer{padding:18px 35px;background:#f5f7fa;color:#8793a3;font-size:11px;text-align:center;border-top:1px solid #edf0f4;}\n"
        ".actions{max-width:850px;margin:20px auto 0;display:flex;justify-content:flex-end;}\n"
        ".print-btn{border:none;background:#2477ce;color:white;padding:12px 22px;border-radius:7px;font-size:14px;font-weight:bold;cursor:pointer;}\n"
        ".print-btn:hover{background:#185da6;}\n"

        "@media(max-width:600px){\n"
        "body{padding:12px 8px;}\n"
        ".header{padding:24px 20px;}\n"
        ".header h1{font-size:21px;}\n"
        ".content{padding:22px 16px;}\n"
        ".info-grid{grid-template-columns:1fr;gap:8px;}\n"
        "table{font-size:11px;}\n"
        "th,td{padding:11px 7px;}\n"
        ".amounts{padding:12px;}\n"
        ".amount-row{font-size:12px;}\n"
        ".total-box{padding:18px 14px;}\n"
        ".total-box span{font-size:13px;}\n"
        ".total-box strong{font-size:22px;}\n"
        ".footer{padding:17px;}\n"
        "}\n"

        "@media print{\n"
        "body{background:white;padding:0;}\n"
        ".invoice{box-shadow:none;max-width:100%%;}\n"
        ".actions{display:none;}\n"
        ".header,.total-box{print-color-adjust:exact;-webkit-print-color-adjust:exact;}\n"
        ".section{break-inside:avoid;}\n"
        "}\n"
        "</style>\n"
        "</head>\n"
        "<body>\n"

        "<div class=\"invoice\">\n"

        "<div class=\"header\">\n"
        "<h1>Electricity & Gas Invoice</h1>\n"
        "<p>Utility Consumption Statement</p>\n"
        "<div class=\"tag\">BILLING STATEMENT</div>\n"
        "</div>\n"

        "<div class=\"content\">\n"

        "<div class=\"info-grid\">\n"
        "<div class=\"info-card\"><span>CLIENT ID</span><strong>%d</strong></div>\n"
        "<div class=\"info-card\"><span>INVOICE ID</span><strong>#%d</strong></div>\n"
        "<div class=\"info-card\"><span>PAYMENT DEADLINE</span><strong>%d Days</strong></div>\n"
        "</div>\n"

        "<div class=\"section\">\n"
        "<h2 class=\"section-title\">01. Meter Readings</h2>\n"
        "<table>\n"
        "<thead><tr><th>Energy</th><th>Previous Index</th><th>Current Index</th><th>Consumption</th></tr></thead>\n"
        "<tbody>\n"
        "<tr><td>Electricity</td><td class=\"number\">%d</td><td class=\"number\">%d</td><td><span class=\"consumption\">%lld</span></td></tr>\n"
        "<tr><td>Gas</td><td class=\"number\">%d</td><td class=\"number\">%d</td><td><span class=\"consumption\">%lld</span></td></tr>\n"
        "</tbody></table>\n"
        "</div>\n"

        "<div class=\"section\">\n"
        "<h2 class=\"section-title\">02. Consumption Breakdown</h2>\n"
        "<table>\n"
        "<thead><tr><th>Tariff Bracket</th><th>Electricity</th><th>Gas</th></tr></thead>\n"
        "<tbody>\n"
        "<tr><td>Bracket 1 (T1)</td><td class=\"number\">%.2f</td><td class=\"number\">%.2f</td></tr>\n"
        "<tr><td>Bracket 2 (T2)</td><td class=\"number\">%.2f</td><td class=\"number\">%.2f</td></tr>\n"
        "<tr><td>Bracket 3 (T3)</td><td class=\"number\">%.2f</td><td class=\"number\">%.2f</td></tr>\n"
        "<tr><td>Bracket 4 (T4)</td><td class=\"number\">%.2f</td><td class=\"number\">%.2f</td></tr>\n"
        "</tbody></table>\n"
        "</div>\n"

        "<div class=\"section\">\n"
        "<h2 class=\"section-title\">03. Amounts, Taxes & Total</h2>\n"
        "<div class=\"amounts\">\n"

        "<div class=\"amount-row\"><span>Electricity (Excl. Tax)</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>Gas (Excl. Tax)</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>Service Fee (Excl. Tax)</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>Other Charges (Excl. Tax)</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row subtotal\"><span>Total Excl. Tax (HT)</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>VAT 9%%</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>VAT 19%%</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>Total VAT</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>Fixed Consumption Fee</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>Housing Tax</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>Contribution</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>REPE</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>RCFE</span><strong>%.2f</strong></div>\n"

        "</div>\n"

        "<div class=\"total-box\"><span>TOTAL AMOUNT DUE</span><strong>%.2f DA</strong></div>\n"
        "</div>\n"
        "</div>\n"

        "<div class=\"footer\">Electricity & Gas Billing Statement<br><br>Thank you for using our services.</div>\n"
        "</div>\n"

        "<div class=\"actions\"><button class=\"print-btn\" onclick=\"window.print()\">Print / Save as PDF</button></div>\n"
        "</body>\n"
        "</html>\n",

        bill.client_id,
        bill.facture_id,
        bill.delay,

        bill.old_elec_index,
        bill.new_elec_index,
        elec_consumption,

        bill.old_gaz_index,
        bill.new_gaz_index,
        gaz_consumption,

        bill.t1_elec, bill.t1_gaz,
        bill.t2_elec, bill.t2_gaz,
        bill.t3_elec, bill.t3_gaz,
        bill.t4_elec, bill.t4_gaz,

        bill.elec_ht,
        bill.gaz_ht,
        bill.redevance_ht,
        bill.other,
        bill.ht,
        bill.total_tva9,
        bill.total_tva19,
        bill.total_tva,
        bill.fixed_consump,
        bill.habit_tax,
        bill.contrib,
        bill.repe,
        bill.rgpe,
        bill.ttc
    );
    if (ferror(fp)) {
        printf("\033[31m[-] Error writing English invoice\033[0m\n");
   }

    if (fclose(fp) == EOF) {
        printf("\033[31m[-] Error closing English invoice\033[0m\n");
    }
	char open_command[100] = "start ";
	strcat(open_command, filename);
    system(open_command);
	printf("\033[32m[+] English invoice saved successfully as %s\033[0m\n", filename);
}

void print_elec_gaz_ar(ElecGazBill bill)
{
    char filename[64];
    snprintf(filename, sizeof(filename), "elec_gaz_bill_ar_%d.html", bill.facture_id); // Create a unique filename for the Arabic invoice based on the bill_id
    FILE* ft = fopen(filename, "w");

    if (ft == NULL) {
        printf("\033[31m[-] Error opening Arabic invoice\033[0m\n");
        return;
    }

    long long elec_consumption =
        (long long)bill.new_elec_index - bill.old_elec_index;

    long long gaz_consumption =
        (long long)bill.new_gaz_index - bill.old_gaz_index;

    fprintf(ft,
        "<!DOCTYPE html>\n"
        "<html lang=\"ar\" dir=\"rtl\">\n"
        "<head>\n"
        "<meta charset=\"UTF-8\">\n"
        "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
        "<title>فاتورة الكهرباء والغاز</title>\n"

        "<link rel=\"preconnect\" href=\"https://fonts.googleapis.com\">\n"
        "<link rel=\"preconnect\" href=\"https://fonts.gstatic.com\" crossorigin>\n"
        "<link href=\"https://fonts.googleapis.com/css2?family=Cairo:wght@400;500;600;700;800&display=swap\" rel=\"stylesheet\">\n"

        "<style>\n"
        "*{box-sizing:border-box;margin:0;padding:0;}\n"
        "body{font-family:'Cairo',Tahoma,Arial,sans-serif;background:#eef2f7;color:#263449;padding:35px 15px;direction:rtl;}\n"
        ".invoice{max-width:850px;margin:auto;background:white;border-radius:14px;overflow:hidden;box-shadow:0 8px 30px rgba(25,45,75,0.09);}\n"
        ".header{background:#172d4d;color:white;padding:30px 35px;}\n"
        ".header h1{font-size:25px;font-weight:800;margin-bottom:8px;}\n"
        ".header p{color:#c4d1e3;font-size:13px;}\n"
        ".header .tag{display:inline-block;margin-top:18px;padding:6px 15px;background:#294b70;color:#dceaff;border-radius:5px;font-size:12px;font-weight:600;}\n"
        ".content{padding:30px 35px;}\n"
        ".section{margin-bottom:30px;}\n"
        ".section-title{font-size:17px;font-weight:800;color:#203b60;margin-bottom:14px;padding-bottom:10px;border-bottom:2px solid #e8edf3;}\n"
        ".info-grid{display:grid;grid-template-columns:repeat(3,1fr);gap:12px;margin-bottom:28px;}\n"
        ".info-card{background:#f5f8fc;border:1px solid #e9eef5;border-radius:8px;padding:14px;}\n"
        ".info-card span{display:block;font-size:11px;color:#7b899b;margin-bottom:7px;}\n"
        ".info-card strong{font-size:14px;color:#243d60;direction:ltr;display:inline-block;}\n"
        "table{width:100%%;border-collapse:collapse;font-size:13px;}\n"
        "thead{background:#edf2f8;color:#304968;}\n"
        "th{padding:13px 12px;text-align:right;font-weight:700;}\n"
        "td{padding:13px 12px;border-bottom:1px solid #edf0f4;}\n"
        "tbody tr:last-child td{border-bottom:none;}\n"
        "tbody tr:hover{background:#f8fafc;}\n"
        ".number{font-weight:600;color:#344b68;direction:ltr;text-align:right;}\n"
        ".consumption{display:inline-block;padding:4px 11px;border-radius:5px;background:#e6f5ed;color:#218454;font-weight:700;direction:ltr;}\n"
        ".amounts{background:#f8fafd;border:1px solid #e9eef5;border-radius:9px;padding:18px 20px;}\n"
        ".amount-row{display:flex;justify-content:space-between;align-items:center;padding:9px 0;font-size:13px;border-bottom:1px solid #edf0f4;gap:15px;}\n"
        ".amount-row:last-child{border-bottom:none;}\n"
        ".amount-row span:first-child{color:#617087;}\n"
        ".amount-row strong{color:#293f5c;white-space:nowrap;direction:ltr;}\n"
        ".amount-row.subtotal{background:#eaf0f7;margin:8px -10px;padding:12px 10px;border-radius:5px;}\n"
        ".amount-row.subtotal span,.amount-row.subtotal strong{color:#1d3b60;font-weight:800;}\n"
        ".total-box{margin-top:22px;padding:22px;border-radius:10px;background:#172d4d;color:white;display:flex;justify-content:space-between;align-items:center;gap:15px;}\n"
        ".total-box span{font-size:15px;font-weight:800;}\n"
        ".total-box strong{font-size:26px;color:#7fe0b0;direction:ltr;}\n"
        ".footer{padding:18px 35px;background:#f5f7fa;color:#8793a3;font-size:11px;text-align:center;border-top:1px solid #edf0f4;}\n"
        ".actions{max-width:850px;margin:20px auto 0;display:flex;justify-content:flex-start;}\n"
        ".print-btn{border:none;background:#2477ce;color:white;padding:12px 22px;border-radius:7px;font-family:inherit;font-size:14px;font-weight:700;cursor:pointer;}\n"
        ".print-btn:hover{background:#185da6;}\n"

        "@media(max-width:600px){\n"
        "body{padding:12px 8px;}\n"
        ".header{padding:24px 20px;}\n"
        ".header h1{font-size:21px;}\n"
        ".content{padding:22px 16px;}\n"
        ".info-grid{grid-template-columns:1fr;gap:8px;}\n"
        "table{font-size:11px;}\n"
        "th,td{padding:11px 7px;}\n"
        ".section-title{font-size:15px;}\n"
        ".amounts{padding:12px;}\n"
        ".amount-row{font-size:11px;}\n"
        ".total-box{padding:18px 14px;}\n"
        ".total-box span{font-size:12px;}\n"
        ".total-box strong{font-size:21px;}\n"
        ".footer{padding:17px;}\n"
        "}\n"

        "@media print{\n"
        "body{background:white;padding:0;}\n"
        ".invoice{box-shadow:none;max-width:100%%;}\n"
        ".actions{display:none;}\n"
        ".header,.total-box{print-color-adjust:exact;-webkit-print-color-adjust:exact;}\n"
        ".section{break-inside:avoid;}\n"
        "}\n"
        "</style>\n"
        "</head>\n"
        "<body>\n"

        "<div class=\"invoice\">\n"

        "<div class=\"header\">\n"
        "<h1>فاتورة الكهرباء والغاز</h1>\n"
        "<p>كشف استهلاك الطاقة والخدمات</p>\n"
        "<div class=\"tag\">فاتورة استهلاك</div>\n"
        "</div>\n"

        "<div class=\"content\">\n"

        "<div class=\"info-grid\">\n"
        "<div class=\"info-card\"><span>رقم الزبون</span><strong>%d</strong></div>\n"
        "<div class=\"info-card\"><span>رقم الفاتورة</span><strong>#%d</strong></div>\n"
        "<div class=\"info-card\"><span>أجل الدفع</span><strong>%d يوم</strong></div>\n"
        "</div>\n"

        "<div class=\"section\">\n"
        "<h2 class=\"section-title\">01. قراءات العدادات</h2>\n"
        "<table>\n"
        "<thead><tr><th>الطاقة</th><th>المؤشر السابق</th><th>المؤشر الحالي</th><th>الاستهلاك</th></tr></thead>\n"
        "<tbody>\n"
        "<tr><td>الكهرباء</td><td class=\"number\">%d</td><td class=\"number\">%d</td><td><span class=\"consumption\">%lld</span></td></tr>\n"
        "<tr><td>الغاز</td><td class=\"number\">%d</td><td class=\"number\">%d</td><td><span class=\"consumption\">%lld</span></td></tr>\n"
        "</tbody></table>\n"
        "</div>\n"

        "<div class=\"section\">\n"
        "<h2 class=\"section-title\">02. تفاصيل الاستهلاك حسب الشرائح</h2>\n"
        "<table>\n"
        "<thead><tr><th>الشريحة</th><th>الكهرباء</th><th>الغاز</th></tr></thead>\n"
        "<tbody>\n"
        "<tr><td>الشريحة الأولى (T1)</td><td class=\"number\">%.2f</td><td class=\"number\">%.2f</td></tr>\n"
        "<tr><td>الشريحة الثانية (T2)</td><td class=\"number\">%.2f</td><td class=\"number\">%.2f</td></tr>\n"
        "<tr><td>الشريحة الثالثة (T3)</td><td class=\"number\">%.2f</td><td class=\"number\">%.2f</td></tr>\n"
        "<tr><td>الشريحة الرابعة (T4)</td><td class=\"number\">%.2f</td><td class=\"number\">%.2f</td></tr>\n"
        "</tbody></table>\n"
        "</div>\n"

        "<div class=\"section\">\n"
        "<h2 class=\"section-title\">03. المبالغ والرسوم والإجمالي</h2>\n"
        "<div class=\"amounts\">\n"

        "<div class=\"amount-row\"><span>الكهرباء (خارج الرسوم)</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>الغاز (خارج الرسوم)</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>رسوم الخدمة (خارج الرسوم)</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>رسوم أخرى (خارج الرسوم)</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row subtotal\"><span>المجموع خارج الرسوم (HT)</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>الرسم على القيمة المضافة 9%%</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>الرسم على القيمة المضافة 19%%</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>مجموع الرسم على القيمة المضافة</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>رسم الاستهلاك الثابت</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>الرسم السكني</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>المساهمة</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>REPE</span><strong>%.2f</strong></div>\n"
        "<div class=\"amount-row\"><span>RCFE</span><strong>%.2f</strong></div>\n"

        "</div>\n"

        "<div class=\"total-box\"><span>المبلغ الإجمالي المستحق</span><strong>%.2f دج</strong></div>\n"
        "</div>\n"
        "</div>\n"

        "<div class=\"footer\">فاتورة استهلاك الكهرباء والغاز<br><br>شكراً لاستخدامكم خدماتنا.</div>\n"
        "</div>\n"

        "<div class=\"actions\"><button class=\"print-btn\" onclick=\"window.print()\">طباعة / حفظ بصيغة PDF</button></div>\n"
        "</body>\n"
        "</html>\n",

        bill.client_id,
        bill.facture_id,
        bill.delay,

        bill.old_elec_index,
        bill.new_elec_index,
        elec_consumption,

        bill.old_gaz_index,
        bill.new_gaz_index,
        gaz_consumption,

        bill.t1_elec, bill.t1_gaz,
        bill.t2_elec, bill.t2_gaz,
        bill.t3_elec, bill.t3_gaz,
        bill.t4_elec, bill.t4_gaz,

        bill.elec_ht,
        bill.gaz_ht,
        bill.redevance_ht,
        bill.other,
        bill.ht,
        bill.total_tva9,
        bill.total_tva19,
        bill.total_tva,
        bill.fixed_consump,
        bill.habit_tax,
        bill.contrib,
        bill.repe,
        bill.rgpe,
        bill.ttc
    );
    if (ferror(ft)) {
        printf("\033[31m[-] Error writing Arabic invoice\033[0m\n");
    }
    if (fclose(ft) == EOF) {
        printf("\033[31m[-] Error closing Arabic invoice\033[0m\n");
    }
    char open_command[100] = "start ";
    strcat(open_command, filename);
    system(open_command);
	printf("\033[32m[+] Arabic invoice saved successfully as %s\033[0m\n", filename);
}
void print_internet_phone_en(InternetPhoneBill bill)
{
    char filename[64];
    snprintf(filename, sizeof(filename), "internet_phone_en%d.html", bill.facture_id);
    FILE* in = fopen(filename, "w");

    if (in == NULL) {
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
            "<div class=\"detail\"><span>Total Months</span><strong>%d</strong></div>\n"         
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

    FILE* intr = fopen(filename, "w");

    if (intr == NULL) {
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
        "<div class=\"detail\"><span>الأشهر الكلية</span><strong>%d</strong></div>\n"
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
void print_water_en(WaterBill bill)
{
    char filename[64];
    snprintf(filename, sizeof(filename), "water_bill_en_%d.html", bill.facture_id);
    FILE* in = fopen(filename, "w");

    if (in == NULL) {
        printf("\033[31m[-] Error opening English water invoice\033[0m\n");
        return;
    }

    fprintf(in,
        "<!DOCTYPE html>\n"
        "<html lang=\"en\">\n"
        "<head>\n"
        "<meta charset=\"UTF-8\">\n"
        "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
        "<title>Water &amp; Sanitation Bill #%d</title>\n"
        "<link rel=\"preconnect\" href=\"https://fonts.googleapis.com\">\n"
        "<link rel=\"preconnect\" href=\"https://fonts.gstatic.com\" crossorigin>\n"
        "<link href=\"https://fonts.googleapis.com/css2?family=Plus+Jakarta+Sans:wght@400;500;600;700;800&display=swap\" rel=\"stylesheet\">\n"
        "<style>\n"
        "*{box-sizing:border-box;margin:0;padding:0}\n"
        "body{font-family:'Plus Jakarta Sans',-apple-system,BlinkMacSystemFont,'Segoe UI',sans-serif;background:#eef5f9;color:#0f2942;padding:36px 16px;line-height:1.5}\n"
        ".sheet{max-width:880px;margin:0 auto;background:#ffffff;border-radius:20px;overflow:hidden;box-shadow:0 20px 50px rgba(11,37,69,.10);border:1px solid #dce9f2}\n"
        ".hero{background:linear-gradient(135deg,#082032 0%%,#0b4f6c 58%%,#0ea5e9 100%%);color:#ffffff;padding:36px 40px 32px;position:relative}\n"
        ".hero-top{display:flex;justify-content:space-between;align-items:center;gap:16px;flex-wrap:wrap}\n"
        ".brand-wrap{display:flex;align-items:center;gap:12px}\n"
        ".drop-icon{width:42px;height:42px;border-radius:12px;background:rgba(255,255,255,.14);backdrop-filter:blur(6px);display:flex;align-items:center;justify-content:center;border:1px solid rgba(255,255,255,.22)}\n"
        ".brand-name{font-size:13px;font-weight:800;letter-spacing:1.8px;text-transform:uppercase;color:#bae6fd}\n"
        ".brand-sub{font-size:11px;color:rgba(255,255,255,.72)}\n"
        ".inv-pill{background:rgba(255,255,255,.14);border:1px solid rgba(255,255,255,.26);padding:8px 16px;border-radius:999px;font-size:12px;font-weight:700;letter-spacing:.5px}\n"
        ".hero-main{margin-top:26px;display:flex;justify-content:space-between;align-items:flex-end;gap:20px;flex-wrap:wrap}\n"
        ".hero h1{font-size:30px;font-weight:800;letter-spacing:-.5px}\n"
        ".hero p{margin-top:6px;font-size:13px;color:#d6eefb}\n"
        ".meta-chips{display:flex;gap:10px;flex-wrap:wrap}\n"
        ".chip{background:rgba(8,32,50,.35);border:1px solid rgba(255,255,255,.18);padding:7px 13px;border-radius:10px;font-size:12px;color:#e0f2fe}\n"
        ".chip strong{color:#ffffff;font-weight:700;margin-left:4px}\n"
        ".kpi-strip{display:grid;grid-template-columns:repeat(3,1fr);gap:14px;padding:24px 40px;background:#f4fafe;border-bottom:1px solid #e1eff7}\n"
        ".kpi{background:#ffffff;border:1px solid #dcebf5;border-radius:14px;padding:16px 18px;box-shadow:0 4px 12px rgba(14,165,233,.04)}\n"
        ".kpi-label{font-size:11px;font-weight:700;text-transform:uppercase;letter-spacing:.8px;color:#64829c}\n"
        ".kpi-val{font-size:22px;font-weight:800;color:#0b3954;margin-top:6px;font-variant-numeric:tabular-nums}\n"
        ".kpi-sub{font-size:12px;color:#7a95ad;margin-top:3px}\n"
        ".body{padding:34px 40px}\n"
        ".sec{margin-bottom:30px}\n"
        ".sec:last-child{margin-bottom:0}\n"
        ".sec-head{display:flex;align-items:center;gap:10px;margin-bottom:16px}\n"
        ".sec-dot{width:8px;height:8px;border-radius:50%%;background:#0ea5e9;box-shadow:0 0 0 4px rgba(14,165,233,.16)}\n"
        ".sec-head h2{font-size:15px;font-weight:800;color:#0b3954;letter-spacing:.2px}\n"
        ".cards-2{display:grid;grid-template-columns:1fr 1fr;gap:16px}\n"
        ".svc-card{border-radius:14px;padding:20px 22px;border:1px solid #e2edf5;background:linear-gradient(180deg,#ffffff 0%%,#f9fcff 100%%);position:relative;overflow:hidden}\n"
        ".svc-card.water{border-top:4px solid #0ea5e9}\n"
        ".svc-card.sanit{border-top:4px solid #0d9488}\n"
        ".svc-tag{font-size:11px;font-weight:700;text-transform:uppercase;letter-spacing:1px;color:#64829c}\n"
        ".svc-card h3{font-size:17px;font-weight:700;color:#0f2942;margin:6px 0 12px}\n"
        ".svc-amt{font-size:24px;font-weight:800;font-variant-numeric:tabular-nums}\n"
        ".svc-card.water .svc-amt{color:#0284c7}\n"
        ".svc-card.sanit .svc-amt{color:#0f766e}\n"
        ".svc-card small{display:block;margin-top:4px;font-size:11px;color:#7b93a8}\n"
        ".table-wrap{border:1px solid #e2edf5;border-radius:14px;overflow:hidden}\n"
        "table{width:100%%;border-collapse:collapse;font-size:13px}\n"
        "thead{background:#f2f8fc}\n"
        "th{padding:13px 16px;text-align:left;font-size:11px;font-weight:800;text-transform:uppercase;letter-spacing:.7px;color:#52718c;border-bottom:1px solid #e2edf5}\n"
        "td{padding:13px 16px;border-bottom:1px solid #edf4f9;color:#1e3a56}\n"
        "tbody tr:last-child td{border-bottom:none}\n"
        "tbody tr:nth-child(even){background:#fafdff}\n"
        ".num{text-align:right;font-variant-numeric:tabular-nums;font-weight:700;direction:ltr}\n"
        ".tier-badge{display:inline-block;padding:3px 9px;border-radius:6px;background:#e0f2fe;color:#0369a1;font-size:11px;font-weight:800;margin-right:8px}\n"
        ".bill-box{border:1px solid #e2edf5;border-radius:16px;padding:22px 24px;background:#fbfdff}\n"
        ".row{display:flex;justify-content:space-between;align-items:center;padding:11px 0;border-bottom:1px dashed #e2edf5;font-size:13px}\n"
        ".row:last-child{border-bottom:none}\n"
        ".row span{color:#5a748c;font-weight:500}\n"
        ".row strong{color:#0f2942;font-weight:700;font-variant-numeric:tabular-nums;direction:ltr}\n"
        ".row.sub{background:#eef7fc;margin:10px -12px;padding:13px 12px;border-radius:10px;border-bottom:none}\n"
        ".row.sub span,.row.sub strong{color:#0b3954;font-weight:800}\n"
        ".total-bar{margin-top:18px;background:linear-gradient(135deg,#082032 0%%,#0b4f6c 100%%);color:#ffffff;padding:24px 26px;border-radius:16px;display:flex;justify-content:space-between;align-items:center;gap:16px;flex-wrap:wrap}\n"
        ".total-bar .lbl{font-size:13px;font-weight:700;letter-spacing:.8px;text-transform:uppercase;color:#bae6fd}\n"
        ".total-bar .sublbl{font-size:11px;color:rgba(255,255,255,.7);margin-top:2px}\n"
        ".total-bar .grand{font-size:30px;font-weight:800;color:#38bdf8;font-variant-numeric:tabular-nums;direction:ltr}\n"
        ".foot{background:#f4f9fc;border-top:1px solid #e2edf5;padding:20px 40px;display:flex;justify-content:space-between;align-items:center;gap:12px;flex-wrap:wrap;font-size:12px;color:#6c869e}\n"
        ".actions{max-width:880px;margin:20px auto 0;display:flex;justify-content:flex-end}\n"
        ".btn{background:linear-gradient(135deg,#0284c7 0%%,#0ea5e9 100%%);color:#ffffff;border:none;border-radius:10px;padding:12px 24px;font-family:inherit;font-size:13px;font-weight:700;cursor:pointer;box-shadow:0 8px 20px rgba(14,165,233,.28)}\n"
        "@media(max-width:640px){body{padding:12px 8px}.hero,.body,.kpi-strip,.foot{padding-left:20px;padding-right:20px}.kpi-strip,.cards-2{grid-template-columns:1fr}.hero h1{font-size:24px}.total-bar .grand{font-size:24px}}\n"
        "@media print{body{padding:0;background:#ffffff}.sheet{box-shadow:none;border:none;border-radius:0;max-width:100%%}.actions{display:none}.hero,.kpi-strip,.svc-card,.total-bar,.tier-badge,.row.sub{print-color-adjust:exact;-webkit-print-color-adjust:exact}}\n"
        "</style>\n"
        "</head>\n"
        "<body>\n"
        "<div class=\"sheet\">\n"
        "<header class=\"hero\">\n"
        "<div class=\"hero-top\">\n"
        "<div class=\"brand-wrap\">\n"
        "<div class=\"drop-icon\"><svg width=\"22\" height=\"22\" viewBox=\"0 0 24 24\" fill=\"none\" stroke=\"#7dd3fc\" stroke-width=\"2.2\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M12 2.69l5.66 5.66a8 8 0 1 1-11.31 0z\"/></svg></div>\n"
        "<div><div class=\"brand-name\">AquaUtility</div><div class=\"brand-sub\">Water &amp; Sanitation Authority</div></div>\n"
        "</div>\n"
        "<div class=\"inv-pill\">INVOICE #%d</div>\n"
        "</div>\n"
        "<div class=\"hero-main\">\n"
        "<div><h1>Water &amp; Sanitation Bill</h1><p>Official Consumption &amp; Billing Statement</p></div>\n"
        "<div class=\"meta-chips\">\n"
        "<div class=\"chip\">Client ID<strong>#%d</strong></div>\n"
        "<div class=\"chip\">Counter ID<strong>#%d</strong></div>\n"
        "</div>\n"
        "</div>\n"
        "</header>\n"
        "<section class=\"kpi-strip\">\n"
        "<div class=\"kpi\"><div class=\"kpi-label\">Total Consumption</div><div class=\"kpi-val\">%.2f m&sup3;</div><div class=\"kpi-sub\">Billed volume</div></div>\n"
        "<div class=\"kpi\"><div class=\"kpi-label\">Meter Index</div><div class=\"kpi-val\">%d &rarr; %d</div><div class=\"kpi-sub\">Old index to new index</div></div>\n"
        "<div class=\"kpi\"><div class=\"kpi-label\">Payment Delay</div><div class=\"kpi-val\">%d days</div><div class=\"kpi-sub\">Recorded delay period</div></div>\n"
        "</section>\n"
        "<main class=\"body\">\n"
        "<section class=\"sec\">\n"
        "<div class=\"sec-head\"><span class=\"sec-dot\"></span><h2>Service Summary</h2></div>\n"
        "<div class=\"cards-2\">\n"
        "<div class=\"svc-card water\"><div class=\"svc-tag\">Drinking Water</div><h3>Water Supply</h3><div class=\"svc-amt\">%.2f DA</div><small>Consumption cost before fixed fees</small></div>\n"
        "<div class=\"svc-card sanit\"><div class=\"svc-tag\">Sanitation</div><h3>Wastewater Service</h3><div class=\"svc-amt\">%.2f DA</div><small>Sanitation cost before fixed fees</small></div>\n"
        "</div>\n"
        "</section>\n"
        "<section class=\"sec\">\n"
        "<div class=\"sec-head\"><span class=\"sec-dot\"></span><h2>Tiered Consumption Breakdown</h2></div>\n"
        "<div class=\"table-wrap\">\n"
        "<table>\n"
        "<thead><tr><th>Tier (Tranche)</th><th class=\"num\">Water (DA)</th><th class=\"num\">Sanitation (DA)</th></tr></thead>\n"
        "<tbody>\n"
        "<tr><td><span class=\"tier-badge\">T1</span>First Tier</td><td class=\"num\">%.2f</td><td class=\"num\">%.2f</td></tr>\n"
        "<tr><td><span class=\"tier-badge\">T2</span>Second Tier</td><td class=\"num\">%.2f</td><td class=\"num\">%.2f</td></tr>\n"
        "<tr><td><span class=\"tier-badge\">T3</span>Third Tier</td><td class=\"num\">%.2f</td><td class=\"num\">%.2f</td></tr>\n"
        "<tr><td><span class=\"tier-badge\">T4</span>Fourth Tier</td><td class=\"num\">%.2f</td><td class=\"num\">%.2f</td></tr>\n"
        "</tbody>\n"
        "</table>\n"
        "</div>\n"
        "</section>\n"
        "<section class=\"sec\">\n"
        "<div class=\"sec-head\"><span class=\"sec-dot\"></span><h2>Fees &amp; Payment Summary</h2></div>\n"
        "<div class=\"bill-box\">\n"
        "<div class=\"row\"><span>Water Consumption Cost</span><strong>%.2f DA</strong></div>\n"
        "<div class=\"row\"><span>Sanitation Cost</span><strong>%.2f DA</strong></div>\n"
        "<div class=\"row\"><span>Fixed Water Fee</span><strong>%.2f DA</strong></div>\n"
        "<div class=\"row\"><span>Fixed Sanitation Fee</span><strong>%.2f DA</strong></div>\n"
        "<div class=\"row\"><span>Management Fee</span><strong>%.2f DA</strong></div>\n"
        "<div class=\"row\"><span>Water Quality Fee</span><strong>%.2f DA</strong></div>\n"
        "<div class=\"row\"><span>Water Economy Fee</span><strong>%.2f DA</strong></div>\n"
        "<div class=\"row sub\"><span>Total Before Tax (HT)</span><strong>%.2f DA</strong></div>\n"
        "<div class=\"row\"><span>VAT (9%%)</span><strong>%.2f DA</strong></div>\n"
        "</div>\n"
        "<div class=\"total-bar\">\n"
        "<div><div class=\"lbl\">Total Amount Due (TTC)</div><div class=\"sublbl\">All taxes and regulatory fees included</div></div>\n"
        "<div class=\"grand\">%.2f DA</div>\n"
        "</div>\n"
        "</section>\n"
        "</main>\n"
        "<footer class=\"foot\">\n"
        "<span>AquaUtility &middot; Water &amp; Sanitation Services</span>\n"
        "<span>Every drop counts &mdash; thank you for conserving water.</span>\n"
        "</footer>\n"
        "</div>\n"
        "<div class=\"actions\"><button class=\"btn\" onclick=\"window.print()\">Print / Save as PDF</button></div>\n"
        "</body>\n"
        "</html>\n",
        bill.facture_id,
        bill.facture_id,
        bill.client_id,
        bill.counter_id,
        bill.consumption,
        bill.old_water_index,
        bill.new_water_index,
        bill.delay,
        bill.water_cost,
        bill.sanitation_cost,
        bill.t1_w, bill.t1_s,
        bill.t2_w, bill.t2_s,
        bill.t3_w, bill.t3_s,
        bill.t4_w, bill.t4_s,
        bill.water_cost,
        bill.sanitation_cost,
        bill.fixed_water_fee,
        bill.fixed_sanitation_fee,
        bill.management_fee,
        bill.water_quality_fee,
        bill.water_economy_fee,
        bill.ht,
        bill.tva9,
        bill.ttc
    );

    if (ferror(in)) {
        printf("\033[31m[-] Error writing English water invoice\033[0m\n");
    }

    if (fclose(in) == EOF) {
        printf("\033[31m[-] Error closing English water invoice\033[0m\n");
    }

    char open_command[100];
    snprintf(open_command, sizeof(open_command), "start %s", filename);
    system(open_command);
    printf("\033[32m[+] English water invoice saved successfully as %s\033[0m\n", filename);
}

void print_water_ar(WaterBill bill)
{
    char filename[64];
    snprintf(filename, sizeof(filename), "water_bill_ar_%d.html", bill.facture_id);
    FILE* intr = fopen(filename, "w");

    if (intr == NULL) {
        printf("\033[31m[-] Error opening Arabic water invoice\033[0m\n");
        return;
    }

    fprintf(intr,
        "<!DOCTYPE html>\n"
        "<html lang=\"ar\" dir=\"rtl\">\n"
        "<head>\n"
        "<meta charset=\"UTF-8\">\n"
        "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
        "<title>فاتورة المياه والتطهير #%d</title>\n"
        "<link rel=\"preconnect\" href=\"https://fonts.googleapis.com\">\n"
        "<link rel=\"preconnect\" href=\"https://fonts.gstatic.com\" crossorigin>\n"
        "<link href=\"https://fonts.googleapis.com/css2?family=Cairo:wght@400;500;600;700;800&display=swap\" rel=\"stylesheet\">\n"
        "<style>\n"
        "*{box-sizing:border-box;margin:0;padding:0}\n"
        "body{font-family:'Cairo',Tahoma,Arial,sans-serif;background:#eef5f9;color:#0f2942;padding:36px 16px;line-height:1.6;direction:rtl}\n"
        ".sheet{max-width:880px;margin:0 auto;background:#ffffff;border-radius:20px;overflow:hidden;box-shadow:0 20px 50px rgba(11,37,69,.10);border:1px solid #dce9f2}\n"
        ".hero{background:linear-gradient(135deg,#082032 0%%,#0b4f6c 58%%,#0ea5e9 100%%);color:#ffffff;padding:36px 40px 32px;position:relative}\n"
        ".hero-top{display:flex;justify-content:space-between;align-items:center;gap:16px;flex-wrap:wrap}\n"
        ".brand-wrap{display:flex;align-items:center;gap:12px}\n"
        ".drop-icon{width:42px;height:42px;border-radius:12px;background:rgba(255,255,255,.14);backdrop-filter:blur(6px);display:flex;align-items:center;justify-content:center;border:1px solid rgba(255,255,255,.22)}\n"
        ".brand-name{font-size:15px;font-weight:800;color:#bae6fd}\n"
        ".brand-sub{font-size:12px;color:rgba(255,255,255,.76)}\n"
        ".inv-pill{background:rgba(255,255,255,.14);border:1px solid rgba(255,255,255,.26);padding:7px 16px;border-radius:999px;font-size:13px;font-weight:700}\n"
        ".hero-main{margin-top:24px;display:flex;justify-content:space-between;align-items:flex-end;gap:20px;flex-wrap:wrap}\n"
        ".hero h1{font-size:30px;font-weight:800}\n"
        ".hero p{margin-top:4px;font-size:14px;color:#d6eefb}\n"
        ".meta-chips{display:flex;gap:10px;flex-wrap:wrap}\n"
        ".chip{background:rgba(8,32,50,.35);border:1px solid rgba(255,255,255,.18);padding:7px 14px;border-radius:10px;font-size:13px;color:#e0f2fe}\n"
        ".chip strong{color:#ffffff;font-weight:700;margin-right:5px}\n"
        ".kpi-strip{display:grid;grid-template-columns:repeat(3,1fr);gap:14px;padding:24px 40px;background:#f4fafe;border-bottom:1px solid #e1eff7}\n"
        ".kpi{background:#ffffff;border:1px solid #dcebf5;border-radius:14px;padding:16px 18px;box-shadow:0 4px 12px rgba(14,165,233,.04)}\n"
        ".kpi-label{font-size:12px;font-weight:700;color:#64829c}\n"
        ".kpi-val{font-size:22px;font-weight:800;color:#0b3954;margin-top:4px;font-variant-numeric:tabular-nums;direction:ltr;text-align:right}\n"
        ".kpi-sub{font-size:12px;color:#7a95ad;margin-top:2px}\n"
        ".body{padding:34px 40px}\n"
        ".sec{margin-bottom:30px}\n"
        ".sec:last-child{margin-bottom:0}\n"
        ".sec-head{display:flex;align-items:center;gap:10px;margin-bottom:16px}\n"
        ".sec-dot{width:8px;height:8px;border-radius:50%%;background:#0ea5e9;box-shadow:0 0 0 4px rgba(14,165,233,.16)}\n"
        ".sec-head h2{font-size:17px;font-weight:800;color:#0b3954}\n"
        ".cards-2{display:grid;grid-template-columns:1fr 1fr;gap:16px}\n"
        ".svc-card{border-radius:14px;padding:20px 22px;border:1px solid #e2edf5;background:linear-gradient(180deg,#ffffff 0%%,#f9fcff 100%%)}\n"
        ".svc-card.water{border-top:4px solid #0ea5e9}\n"
        ".svc-card.sanit{border-top:4px solid #0d9488}\n"
        ".svc-tag{font-size:12px;font-weight:700;color:#64829c}\n"
        ".svc-card h3{font-size:18px;font-weight:800;color:#0f2942;margin:4px 0 10px}\n"
        ".svc-amt{font-size:24px;font-weight:800;font-variant-numeric:tabular-nums;direction:ltr;text-align:right}\n"
        ".svc-card.water .svc-amt{color:#0284c7}\n"
        ".svc-card.sanit .svc-amt{color:#0f766e}\n"
        ".svc-card small{display:block;margin-top:4px;font-size:12px;color:#7b93a8}\n"
        ".table-wrap{border:1px solid #e2edf5;border-radius:14px;overflow:hidden}\n"
        "table{width:100%%;border-collapse:collapse;font-size:14px}\n"
        "thead{background:#f2f8fc}\n"
        "th{padding:13px 16px;text-align:right;font-size:13px;font-weight:800;color:#52718c;border-bottom:1px solid #e2edf5}\n"
        "td{padding:13px 16px;border-bottom:1px solid #edf4f9;color:#1e3a56}\n"
        "tbody tr:last-child td{border-bottom:none}\n"
        "tbody tr:nth-child(even){background:#fafdff}\n"
        ".num{text-align:left;font-variant-numeric:tabular-nums;font-weight:700;direction:ltr}\n"
        ".tier-badge{display:inline-block;padding:2px 9px;border-radius:6px;background:#e0f2fe;color:#0369a1;font-size:12px;font-weight:800;margin-left:8px}\n"
        ".bill-box{border:1px solid #e2edf5;border-radius:16px;padding:22px 24px;background:#fbfdff}\n"
        ".row{display:flex;justify-content:space-between;align-items:center;padding:11px 0;border-bottom:1px dashed #e2edf5;font-size:14px}\n"
        ".row:last-child{border-bottom:none}\n"
        ".row span{color:#5a748c;font-weight:600}\n"
        ".row strong{color:#0f2942;font-weight:700;font-variant-numeric:tabular-nums;direction:ltr}\n"
        ".row.sub{background:#eef7fc;margin:10px -12px;padding:13px 12px;border-radius:10px;border-bottom:none}\n"
        ".row.sub span,.row.sub strong{color:#0b3954;font-weight:800}\n"
        ".total-bar{margin-top:18px;background:linear-gradient(135deg,#082032 0%%,#0b4f6c 100%%);color:#ffffff;padding:24px 26px;border-radius:16px;display:flex;justify-content:space-between;align-items:center;gap:16px;flex-wrap:wrap}\n"
        ".total-bar .lbl{font-size:15px;font-weight:800;color:#bae6fd}\n"
        ".total-bar .sublbl{font-size:12px;color:rgba(255,255,255,.72);margin-top:2px}\n"
        ".total-bar .grand{font-size:30px;font-weight:800;color:#38bdf8;font-variant-numeric:tabular-nums;direction:ltr}\n"
        ".foot{background:#f4f9fc;border-top:1px solid #e2edf5;padding:20px 40px;display:flex;justify-content:space-between;align-items:center;gap:12px;flex-wrap:wrap;font-size:13px;color:#6c869e}\n"
        ".actions{max-width:880px;margin:20px auto 0;display:flex;justify-content:flex-start}\n"
        ".btn{background:linear-gradient(135deg,#0284c7 0%%,#0ea5e9 100%%);color:#ffffff;border:none;border-radius:10px;padding:12px 24px;font-family:inherit;font-size:14px;font-weight:800;cursor:pointer;box-shadow:0 8px 20px rgba(14,165,233,.28)}\n"
        "@media(max-width:640px){body{padding:12px 8px}.hero,.body,.kpi-strip,.foot{padding-left:20px;padding-right:20px}.kpi-strip,.cards-2{grid-template-columns:1fr}.hero h1{font-size:24px}.total-bar .grand{font-size:24px}}\n"
        "@media print{body{padding:0;background:#ffffff}.sheet{box-shadow:none;border:none;border-radius:0;max-width:100%%}.actions{display:none}.hero,.kpi-strip,.svc-card,.total-bar,.tier-badge,.row.sub{print-color-adjust:exact;-webkit-print-color-adjust:exact}}\n"
        "</style>\n"
        "</head>\n"
        "<body>\n"
        "<div class=\"sheet\">\n"
        "<header class=\"hero\">\n"
        "<div class=\"hero-top\">\n"
        "<div class=\"brand-wrap\">\n"
        "<div class=\"drop-icon\"><svg width=\"22\" height=\"22\" viewBox=\"0 0 24 24\" fill=\"none\" stroke=\"#7dd3fc\" stroke-width=\"2.2\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"M12 2.69l5.66 5.66a8 8 0 1 1-11.31 0z\"/></svg></div>\n"
        "<div><div class=\"brand-name\">خدمات المياه والتطهير</div><div class=\"brand-sub\">المؤسسة العمومية لتوزيع المياه</div></div>\n"
        "</div>\n"
        "<div class=\"inv-pill\">فاتورة رقم #%d</div>\n"
        "</div>\n"
        "<div class=\"hero-main\">\n"
        "<div><h1>فاتورة المياه والتطهير</h1><p>كشف حساب الاستهلاك والخدمات</p></div>\n"
        "<div class=\"meta-chips\">\n"
        "<div class=\"chip\">رقم الزبون<strong>#%d</strong></div>\n"
        "<div class=\"chip\">رقم العداد<strong>#%d</strong></div>\n"
        "</div>\n"
        "</div>\n"
        "</header>\n"
        "<section class=\"kpi-strip\">\n"
        "<div class=\"kpi\"><div class=\"kpi-label\">إجمالي الاستهلاك</div><div class=\"kpi-val\">%.2f m&sup3;</div><div class=\"kpi-sub\">الحجم المفوتر بالمتر المكعب</div></div>\n"
        "<div class=\"kpi\"><div class=\"kpi-label\">قراءة العداد</div><div class=\"kpi-val\">%d &rarr; %d</div><div class=\"kpi-sub\">من المؤشر القديم إلى الجديد</div></div>\n"
        "<div class=\"kpi\"><div class=\"kpi-label\">التأخير في الدفع</div><div class=\"kpi-val\">%d يوم</div><div class=\"kpi-sub\">مدة التأخير المسجلة</div></div>\n"
        "</section>\n"
        "<main class=\"body\">\n"
        "<section class=\"sec\">\n"
        "<div class=\"sec-head\"><span class=\"sec-dot\"></span><h2>ملخص الخدمات</h2></div>\n"
        "<div class=\"cards-2\">\n"
        "<div class=\"svc-card water\"><div class=\"svc-tag\">المياه الصالحة للشرب</div><h3>استهلاك المياه</h3><div class=\"svc-amt\">%.2f دج</div><small>تكلفة الاستهلاك قبل الرسوم الثابتة</small></div>\n"
        "<div class=\"svc-card sanit\"><div class=\"svc-tag\">التطهير</div><h3>خدمة الصرف الصحي</h3><div class=\"svc-amt\">%.2f دج</div><small>تكلفة التطهير قبل الرسوم الثابتة</small></div>\n"
        "</div>\n"
        "</section>\n"
        "<section class=\"sec\">\n"
        "<div class=\"sec-head\"><span class=\"sec-dot\"></span><h2>تفاصيل الاستهلاك حسب الأشطر</h2></div>\n"
        "<div class=\"table-wrap\">\n"
        "<table>\n"
        "<thead><tr><th>الشطر</th><th class=\"num\">المياه (دج)</th><th class=\"num\">التطهير (دج)</th></tr></thead>\n"
        "<tbody>\n"
        "<tr><td><span class=\"tier-badge\">T1</span>الشطر الأول</td><td class=\"num\">%.2f</td><td class=\"num\">%.2f</td></tr>\n"
        "<tr><td><span class=\"tier-badge\">T2</span>الشطر الثاني</td><td class=\"num\">%.2f</td><td class=\"num\">%.2f</td></tr>\n"
        "<tr><td><span class=\"tier-badge\">T3</span>الشطر الثالث</td><td class=\"num\">%.2f</td><td class=\"num\">%.2f</td></tr>\n"
        "<tr><td><span class=\"tier-badge\">T4</span>الشطر الرابع</td><td class=\"num\">%.2f</td><td class=\"num\">%.2f</td></tr>\n"
        "</tbody>\n"
        "</table>\n"
        "</div>\n"
        "</section>\n"
        "<section class=\"sec\">\n"
        "<div class=\"sec-head\"><span class=\"sec-dot\"></span><h2>الرسوم والملخص المالي</h2></div>\n"
        "<div class=\"bill-box\">\n"
        "<div class=\"row\"><span>تكلفة استهلاك المياه</span><strong>%.2f دج</strong></div>\n"
        "<div class=\"row\"><span>تكلفة خدمة التطهير</span><strong>%.2f دج</strong></div>\n"
        "<div class=\"row\"><span>الاشتراك الثابت للمياه</span><strong>%.2f دج</strong></div>\n"
        "<div class=\"row\"><span>الاشتراك الثابت للتطهير</span><strong>%.2f دج</strong></div>\n"
        "<div class=\"row\"><span>رسوم التسيير</span><strong>%.2f دج</strong></div>\n"
        "<div class=\"row\"><span>رسم جودة المياه</span><strong>%.2f دج</strong></div>\n"
        "<div class=\"row\"><span>رسم اقتصاد المياه</span><strong>%.2f دج</strong></div>\n"
        "<div class=\"row sub\"><span>المجموع قبل الرسوم (HT)</span><strong>%.2f دج</strong></div>\n"
        "<div class=\"row\"><span>الرسم على القيمة المضافة (9%%)</span><strong>%.2f دج</strong></div>\n"
        "</div>\n"
        "<div class=\"total-bar\">\n"
        "<div><div class=\"lbl\">المبلغ الإجمالي الواجب دفعه (TTC)</div><div class=\"sublbl\">شامل جميع الضرائب والرسوم القانونية</div></div>\n"
        "<div class=\"grand\">%.2f دج</div>\n"
        "</div>\n"
        "</section>\n"
        "</main>\n"
        "<footer class=\"foot\">\n"
        "<span>خدمات المياه والتطهير &middot; كشف الحساب</span>\n"
        "<span>كل قطرة ماء ثمينة &mdash; شكراً لمساهمتكم في الحفاظ عليها.</span>\n"
        "</footer>\n"
        "</div>\n"
        "<div class=\"actions\"><button class=\"btn\" onclick=\"window.print()\">طباعة الفاتورة / حفظ PDF</button></div>\n"
        "</body>\n"
        "</html>\n",
        bill.facture_id,
        bill.facture_id,
        bill.client_id,
        bill.counter_id,
        bill.consumption,
        bill.old_water_index,
        bill.new_water_index,
        bill.delay,
        bill.water_cost,
        bill.sanitation_cost,
        bill.t1_w, bill.t1_s,
        bill.t2_w, bill.t2_s,
        bill.t3_w, bill.t3_s,
        bill.t4_w, bill.t4_s,
        bill.water_cost,
        bill.sanitation_cost,
        bill.fixed_water_fee,
        bill.fixed_sanitation_fee,
        bill.management_fee,
        bill.water_quality_fee,
        bill.water_economy_fee,
        bill.ht,
        bill.tva9,
        bill.ttc
    );

    if (ferror(intr)) {
        printf("\033[31m[-] Error writing Arabic water invoice\033[0m\n");
    }

    if (fclose(intr) == EOF) {
        printf("\033[31m[-] Error closing Arabic water invoice\033[0m\n");
    }

    char open_command[100];
    snprintf(open_command, sizeof(open_command), "start %s", filename);
    system(open_command);
    printf("\033[32m[+] Arabic water invoice saved successfully as %s\033[0m\n", filename);
}