#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include "water.h"

void print_water_en(WaterBill bill)
{
    char filename[64];
    snprintf(filename, sizeof(filename), "water_bill_en_%d.html", bill.facture_id);
    FILE *in = fopen(filename, "w");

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
    FILE *intr = fopen(filename, "w");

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