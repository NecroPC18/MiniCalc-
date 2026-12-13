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