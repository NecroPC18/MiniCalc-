#ifndef MAIL_SENDER_H
#define MAIL_SENDER_H
#include <BillTypes.h>
#include <stddef.h>

typedef struct {
    const char* smtp_url;
    const char* username;
    const char* password;
    const char* from;
    const char* to;             /* Single recipient email */
    const char* subject;
    const char* text_body;
    const char* html_body;
    const char* const* files;
    size_t file_count;
    int use_ssl;
    long timeout_seconds;
} MailMessage;

int MailSend(const MailMessage* msg);
char* build_elec_gaz_bill_html(ElecGazBill* elec_gaz_bill);
char* build_water_bill_html(WaterBill* water_bill);
char* build_int_phone_bill_html(InternetPhoneBill* int_phone_bill);
#endif /* MAIL_SENDER_H */