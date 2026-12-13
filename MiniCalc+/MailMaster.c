//This libarry provided by NightmareEclipsee from GITHUB. We thank him very much.
//We as 1CP3 groupe 5 didn't write this library, but NightmareEclipsee wrote it, and we just used it in our project. We didn't modify it, but we just added a function to build the HTML content of the bill.
#include "MailMaster.h"
#include "BillTypes.h"
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * Adds the plain text and/or HTML body to the email.
 * Returns 0 on success, -1 on failure.
 */
static int attach_body(curl_mime* mime, const MailMessage* msg) {
    int has_text = (msg->text_body != NULL && msg->text_body[0] != '\0');
    int has_html = (msg->html_body != NULL && msg->html_body[0] != '\0');

    if (has_text) {
        curl_mimepart* text_part = curl_mime_addpart(mime);
        if (!text_part) {
            fprintf(stderr, "\033[31m[-] Failed to create text body part\033[0m\n");
            return -1;
        }
        curl_mime_data(text_part, msg->text_body, CURL_ZERO_TERMINATED);
        curl_mime_type(text_part, "text/plain; charset=UTF-8");
    }

    if (has_html) {
        curl_mimepart* html_part = curl_mime_addpart(mime);
        if (!html_part) {
            fprintf(stderr, "\033[31m[-] Failed to create HTML body part\033[0m\n");
            return -1;
        }
        curl_mime_data(html_part, msg->html_body, CURL_ZERO_TERMINATED);
        curl_mime_type(html_part, "text/html; charset=UTF-8");
    }

    if (!has_text && !has_html) {
        curl_mimepart* empty_part = curl_mime_addpart(mime);
        if (!empty_part) {
            fprintf(stderr, "\033[31m[-] Failed to create empty body part\033[0m\n");
            return -1;
        }
        curl_mime_data(empty_part, "", CURL_ZERO_TERMINATED);
        curl_mime_type(empty_part, "text/plain; charset=UTF-8");
    }

    return 0;
}

/*
 * Attaches files from msg->files (up to msg->file_count, or until NULL if file_count == 0).
 * Returns 0 on success, -1 on failure.
 */
static int attach_files(curl_mime* mime, const MailMessage* msg) {
    if (!msg->files) {
        return 0;
    }

    size_t i = 0;
    while (1) {
        if (msg->file_count > 0 && i >= msg->file_count) {
            break;
        }
        if (msg->file_count == 0 && msg->files[i] == NULL) {
            break;
        }

        const char* path = msg->files[i];
        i++;

        if (!path || path[0] == '\0') {
            continue;
        }

        curl_mimepart* part = curl_mime_addpart(mime);
        if (!part) {
            fprintf(stderr, "\033[31m[-] Failed to create MIME part for attachment: %s\033[0m\n", path);
            return -1;
        }

        CURLcode res = curl_mime_filedata(part, path);
        if (res != CURLE_OK) {
            fprintf(stderr, "\033[31m[-] Failed to attach file '%s': %s\033[0m\n", path, curl_easy_strerror(res));
            return -1;
        }

        curl_mime_encoder(part, "base64");
    }

    return 0;
}

char* build_elec_gaz_bill_html(const ElecGazBill* elec_gaz_bill) {
    if (!elec_gaz_bill) {
        fprintf(stderr, "\033[31m[-] elec_gaz_bill is NULL\033[0m\n");
        return NULL;
    }

    int elec_diff = elec_gaz_bill->new_elec_index - elec_gaz_bill->old_elec_index;
    int gaz_diff = elec_gaz_bill->new_gaz_index - elec_gaz_bill->old_gaz_index;

    int needed = snprintf(
        NULL, 0,
        "<!DOCTYPE html>"
        "<html><body style=\"font-family:Arial,Helvetica,sans-serif;color:#222;background:#f5f7fa;padding:20px;\">"
        "<div style=\"max-width:680px;margin:0 auto;background:#ffffff;border:1px solid #dde3ea;border-radius:6px;padding:24px;\">"
        "<h2 style=\"margin:0 0 8px 0;color:#0b5ed7;\">Facture &Eacute;lectricit&eacute; &amp; Gaz</h2>"
        "<p style=\"margin:0 0 18px 0;color:#555;font-size:14px;\">"
        "<strong>Client ID:</strong> %d &nbsp;|&nbsp; "
        "<strong>Facture ID:</strong> #%d &nbsp;|&nbsp; "
        "<strong>D&eacute;lai de paiement:</strong> %d jours"
        "</p>"

        "<h3 style=\"margin:16px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">Index Compteurs</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr style=\"background:#f0f4f8;text-align:left;\"><th>&Eacute;nergie</th><th>Ancien Index</th><th>Nouvel Index</th><th>Consommation</th></tr>"
        "<tr><td>&Eacute;lectricit&eacute;</td><td>%d</td><td>%d</td><td>%d</td></tr>"
        "<tr><td>Gaz</td><td>%d</td><td>%d</td><td>%d</td></tr>"
        "</table>"

        "<h3 style=\"margin:18px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">D&eacute;tail par Tranche</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr style=\"background:#f0f4f8;text-align:left;\"><th>Tranche</th><th>&Eacute;lectricit&eacute;</th><th>Gaz</th></tr>"
        "<tr><td>Tranche 1 (T1)</td><td>%.2f</td><td>%.2f</td></tr>"
        "<tr><td>Tranche 2 (T2)</td><td>%.2f</td><td>%.2f</td></tr>"
        "<tr><td>Tranche 3 (T3)</td><td>%.2f</td><td>%.2f</td></tr>"
        "<tr><td>Tranche 4 (T4)</td><td>%.2f</td><td>%.2f</td></tr>"
        "</table>"

        "<h3 style=\"margin:18px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">Montants HT, Taxes &amp; Total TTC</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr><td>&Eacute;lectricit&eacute; HT</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Gaz HT</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Redevance HT</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Autres (HT)</td><td align=\"right\">%.2f</td></tr>"
        "<tr style=\"background:#fafbfc;\"><td><strong>Total HT</strong></td><td align=\"right\"><strong>%.2f</strong></td></tr>"
        "<tr><td>TVA 9%%</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>TVA 19%%</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Total TVA</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Consommation Fixe</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Taxe Habitation</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Contribution</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>REPE</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>RGPE</td><td align=\"right\">%.2f</td></tr>"
        "<tr style=\"background:#e8f1ff;font-size:15px;\">"
        "<td><strong>Total &agrave; payer (TTC)</strong></td>"
        "<td align=\"right\"><strong>%.2f</strong></td>"
        "</tr>"
        "</table>"
        "</div></body></html>",
        elec_gaz_bill->client_id, elec_gaz_bill->facture_id, elec_gaz_bill->delay,
        elec_gaz_bill->old_elec_index, elec_gaz_bill->new_elec_index, elec_diff,
        elec_gaz_bill->old_gaz_index, elec_gaz_bill->new_gaz_index, gaz_diff,
        elec_gaz_bill->t1_elec, elec_gaz_bill->t1_gaz,
        elec_gaz_bill->t2_elec, elec_gaz_bill->t2_gaz,
        elec_gaz_bill->t3_elec, elec_gaz_bill->t3_gaz,
        elec_gaz_bill->t4_elec, elec_gaz_bill->t4_gaz,
        elec_gaz_bill->elec_ht,
        elec_gaz_bill->gaz_ht,
        elec_gaz_bill->redevance_ht,
        elec_gaz_bill->other,
        elec_gaz_bill->ht,
        elec_gaz_bill->total_tva9,
        elec_gaz_bill->total_tva19,
        elec_gaz_bill->total_tva,
        elec_gaz_bill->fixed_consump,
        elec_gaz_bill->habit_tax,
        elec_gaz_bill->contrib,
        elec_gaz_bill->repe,
        elec_gaz_bill->rgpe,
        elec_gaz_bill->ttc
    );

    if (needed < 0) {
        fprintf(stderr, "\033[31m[-] Failed to measure HTML size\033[0m\n");
        return NULL;
    }

    char* html = (char*)malloc((size_t)needed + 1);
    if (!html) {
        fprintf(stderr, "\033[31m[-] Failed to allocate HTML memory\033[0m\n");
        return NULL;
    }

    snprintf(
        html, (size_t)needed + 1,
        "<!DOCTYPE html>"
        "<html><body style=\"font-family:Arial,Helvetica,sans-serif;color:#222;background:#f5f7fa;padding:20px;\">"
        "<div style=\"max-width:680px;margin:0 auto;background:#ffffff;border:1px solid #dde3ea;border-radius:6px;padding:24px;\">"
        "<h2 style=\"margin:0 0 8px 0;color:#0b5ed7;\">Facture &Eacute;lectricit&eacute; &amp; Gaz</h2>"
        "<p style=\"margin:0 0 18px 0;color:#555;font-size:14px;\">"
        "<strong>Client ID:</strong> %d &nbsp;|&nbsp; "
        "<strong>Facture ID:</strong> #%d &nbsp;|&nbsp; "
        "<strong>D&eacute;lai de paiement:</strong> %d jours"
        "</p>"

        "<h3 style=\"margin:16px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">Index Compteurs</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr style=\"background:#f0f4f8;text-align:left;\"><th>&Eacute;nergie</th><th>Ancien Index</th><th>Nouvel Index</th><th>Consommation</th></tr>"
        "<tr><td>&Eacute;lectricit&eacute;</td><td>%d</td><td>%d</td><td>%d</td></tr>"
        "<tr><td>Gaz</td><td>%d</td><td>%d</td><td>%d</td></tr>"
        "</table>"

        "<h3 style=\"margin:18px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">D&eacute;tail par Tranche</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr style=\"background:#f0f4f8;text-align:left;\"><th>Tranche</th><th>&Eacute;lectricit&eacute;</th><th>Gaz</th></tr>"
        "<tr><td>Tranche 1 (T1)</td><td>%.2f</td><td>%.2f</td></tr>"
        "<tr><td>Tranche 2 (T2)</td><td>%.2f</td><td>%.2f</td></tr>"
        "<tr><td>Tranche 3 (T3)</td><td>%.2f</td><td>%.2f</td></tr>"
        "<tr><td>Tranche 4 (T4)</td><td>%.2f</td><td>%.2f</td></tr>"
        "</table>"

        "<h3 style=\"margin:18px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">Montants HT, Taxes &amp; Total TTC</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr><td>&Eacute;lectricit&eacute; HT</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Gaz HT</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Redevance HT</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Autres (HT)</td><td align=\"right\">%.2f</td></tr>"
        "<tr style=\"background:#fafbfc;\"><td><strong>Total HT</strong></td><td align=\"right\"><strong>%.2f</strong></td></tr>"
        "<tr><td>TVA 9%%</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>TVA 19%%</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Total TVA</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Consommation Fixe</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Taxe Habitation</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Contribution</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>REPE</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>RGPE</td><td align=\"right\">%.2f</td></tr>"
        "<tr style=\"background:#e8f1ff;font-size:15px;\">"
        "<td><strong>Total &agrave; payer (TTC)</strong></td>"
        "<td align=\"right\"><strong>%.2f</strong></td>"
        "</tr>"
        "</table>"
        "</div></body></html>",
        elec_gaz_bill->client_id, elec_gaz_bill->facture_id, elec_gaz_bill->delay,
        elec_gaz_bill->old_elec_index, elec_gaz_bill->new_elec_index, elec_diff,
        elec_gaz_bill->old_gaz_index, elec_gaz_bill->new_gaz_index, gaz_diff,
        elec_gaz_bill->t1_elec, elec_gaz_bill->t1_gaz,
        elec_gaz_bill->t2_elec, elec_gaz_bill->t2_gaz,
        elec_gaz_bill->t3_elec, elec_gaz_bill->t3_gaz,
        elec_gaz_bill->t4_elec, elec_gaz_bill->t4_gaz,
        elec_gaz_bill->elec_ht,
        elec_gaz_bill->gaz_ht,
        elec_gaz_bill->redevance_ht,
        elec_gaz_bill->other,
        elec_gaz_bill->ht,
        elec_gaz_bill->total_tva9,
        elec_gaz_bill->total_tva19,
        elec_gaz_bill->total_tva,
        elec_gaz_bill->fixed_consump,
        elec_gaz_bill->habit_tax,
        elec_gaz_bill->contrib,
        elec_gaz_bill->repe,
        elec_gaz_bill->rgpe,
        elec_gaz_bill->ttc
    );

    return html;
}

int MailSend(const MailMessage* msg) {
    if (!msg) {
        fprintf(stderr, "\033[31m[-] Missing required fields (smtp_url, from, or to)\033[0m\n");
        return -1;
    }

    MailMessage m = *msg;

    if (!m.smtp_url || !m.from || !m.to || m.to[0] == '\0') {
        fprintf(stderr, "\033[31m[-] Missing required fields (smtp_url, from, or to)\033[0m\n");
        return -1;
    }

    CURL* curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "\033[31m[-] Failed to initialize libcurl\033[0m\n");
        return -1;
    }

    char curl_err[CURL_ERROR_SIZE] = { 0 };
    struct curl_slist* recipients = NULL;
    struct curl_slist* headers = NULL;
    curl_mime* mime = NULL;
    int status = -1;

    curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, curl_err);
    curl_easy_setopt(curl, CURLOPT_URL, m.smtp_url);
    curl_easy_setopt(curl, CURLOPT_MAIL_FROM, m.from);

    if (m.username && m.username[0] != '\0') {
        curl_easy_setopt(curl, CURLOPT_USERNAME, m.username);
    }
    if (m.password && m.password[0] != '\0') {
        curl_easy_setopt(curl, CURLOPT_PASSWORD, m.password);
    }
    if (m.use_ssl) {
        curl_easy_setopt(curl, CURLOPT_USE_SSL, (long)CURLUSESSL_ALL);
    }
    if (m.timeout_seconds > 0) {
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, m.timeout_seconds);
    }

    recipients = curl_slist_append(recipients, m.to);
    if (!recipients) {
        fprintf(stderr, "\033[31m[-] Failed to set recipient\033[0m\n");
        goto cleanup;
    }
    curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

    char header_buf[1024];

    snprintf(header_buf, sizeof(header_buf), "From: %s", m.from);
    headers = curl_slist_append(headers, header_buf);

    snprintf(header_buf, sizeof(header_buf), "To: %s", m.to);
    headers = curl_slist_append(headers, header_buf);

    if (m.subject && m.subject[0] != '\0') {
        snprintf(header_buf, sizeof(header_buf), "Subject: %s", m.subject);
        headers = curl_slist_append(headers, header_buf);
    }

    if (!headers) {
        fprintf(stderr, "\033[31m[-] Failed to set email headers\033[0m\n");
        goto cleanup;
    }
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    mime = curl_mime_init(curl);
    if (!mime) {
        fprintf(stderr, "\033[31m[-] Failed to initialize MIME\033[0m\n");
        goto cleanup;
    }

    if (attach_body(mime, msg) != 0) {
        goto cleanup;
    }

    if (attach_files(mime, msg) != 0) {
        goto cleanup;
    }

    curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        if (curl_err[0] != '\0') {
            fprintf(stderr, "\033[31m[-] libcurl error: %s\033[0m\n", curl_err);
        }
        else {
            fprintf(stderr, "\033[31m[-] libcurl error: %s\033[0m\n", curl_easy_strerror(res));
        }
        goto cleanup;
    }

    status = 0;

cleanup:
    if (mime) curl_mime_free(mime);
    if (headers) curl_slist_free_all(headers);
    if (recipients) curl_slist_free_all(recipients);
    curl_easy_cleanup(curl);
    return status;
}
char* build_water_bill_html(WaterBill* water_bill) {
    int index_diff = water_bill->new_water_index - water_bill->old_water_index;
    int needed = snprintf(
        NULL, 0,
        "<!DOCTYPE html>"
        "<html><body style=\"font-family:Arial,Helvetica,sans-serif;color:#222;background:#f5f7fa;padding:20px;\">"
        "<div style=\"max-width:680px;margin:0 auto;background:#ffffff;border:1px solid #dde3ea;border-radius:6px;padding:24px;\">"
        "<h2 style=\"margin:0 0 8px 0;color:#0b5ed7;\">Facture d&apos;Eau &amp; Assainissement</h2>"
        "<p style=\"margin:0 0 18px 0;color:#555;font-size:14px;\">"
        "<strong>Client ID:</strong> %d &nbsp;|&nbsp; "
        "<strong>Facture ID:</strong> #%d &nbsp;|&nbsp; "
        "<strong>Compteur ID:</strong> #%d &nbsp;|&nbsp; "
        "<strong>D&eacute;lai de paiement:</strong> %d jours"
        "</p>"

        "<h3 style=\"margin:16px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">Index Compteur</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr style=\"background:#f0f4f8;text-align:left;\"><th>Ancien Index</th><th>Nouvel Index</th><th>Diff&eacute;rence Index</th><th>Consommation</th></tr>"
        "<tr><td>%d</td><td>%d</td><td>%d</td><td>%.2f</td></tr>"
        "</table>"

        "<h3 style=\"margin:18px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">D&eacute;tail par Tranche</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr style=\"background:#f0f4f8;text-align:left;\"><th>Tranche</th><th>Eau (t*_w)</th><th>Assainissement (t*_s)</th></tr>"
        "<tr><td>Tranche 1 (T1)</td><td>%.2f</td><td>%.2f</td></tr>"
        "<tr><td>Tranche 2 (T2)</td><td>%.2f</td><td>%.2f</td></tr>"
        "<tr><td>Tranche 3 (T3)</td><td>%.2f</td><td>%.2f</td></tr>"
        "<tr><td>Tranche 4 (T4)</td><td>%.2f</td><td>%.2f</td></tr>"
        "</table>"

        "<h3 style=\"margin:18px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">Co&ucirc;ts, Redevances, HT, TVA &amp; Total TTC</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr><td>Co&ucirc;t Eau</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Co&ucirc;t Assainissement</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Redevance Eau Fixe</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Redevance Assainissement Fixe</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Frais de Gestion</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Redevance Qualit&eacute; Eau</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Redevance &Eacute;conomie Eau</td><td align=\"right\">%.2f</td></tr>"
        "<tr style=\"background:#fafbfc;\"><td><strong>Total HT</strong></td><td align=\"right\"><strong>%.2f</strong></td></tr>"
        "<tr><td>TVA 9%%</td><td align=\"right\">%.2f</td></tr>"
        "<tr style=\"background:#e8f1ff;font-size:15px;\">"
        "<td><strong>Total &agrave; payer (TTC)</strong></td>"
        "<td align=\"right\"><strong>%.2f</strong></td>"
        "</tr>"
        "</table>"
        "</div></body></html>",
        water_bill->client_id,
        water_bill->facture_id,
        water_bill->counter_id,
        water_bill->delay,
        water_bill->old_water_index,
        water_bill->new_water_index,
        index_diff,
        water_bill->consumption,
        water_bill->t1_w, water_bill->t1_s,
        water_bill->t2_w, water_bill->t2_s,
        water_bill->t3_w, water_bill->t3_s,
        water_bill->t4_w, water_bill->t4_s,
        water_bill->water_cost,
        water_bill->sanitation_cost,
        water_bill->fixed_water_fee,
        water_bill->fixed_sanitation_fee,
        water_bill->management_fee,
        water_bill->water_quality_fee,
        water_bill->water_economy_fee,
        water_bill->ht,
        water_bill->tva9,
        water_bill->ttc
    );

    if (needed < 0) {
        fprintf(stderr, "\033[31m[-] Failed to measure water bill HTML size\033[0m\n");
        return NULL;
    }

    char* html = (char*)malloc((size_t)needed + 1);
    if (!html) {
        fprintf(stderr, "\033[31m[-] Failed to allocate water bill HTML memory\033[0m\n");
        return NULL;
    }

    snprintf(
        html, (size_t)needed + 1,
        "<!DOCTYPE html>"
        "<html><body style=\"font-family:Arial,Helvetica,sans-serif;color:#222;background:#f5f7fa;padding:20px;\">"
        "<div style=\"max-width:680px;margin:0 auto;background:#ffffff;border:1px solid #dde3ea;border-radius:6px;padding:24px;\">"
        "<h2 style=\"margin:0 0 8px 0;color:#0b5ed7;\">Facture d&apos;Eau &amp; Assainissement</h2>"
        "<p style=\"margin:0 0 18px 0;color:#555;font-size:14px;\">"
        "<strong>Client ID:</strong> %d &nbsp;|&nbsp; "
        "<strong>Facture ID:</strong> #%d &nbsp;|&nbsp; "
        "<strong>Compteur ID:</strong> #%d &nbsp;|&nbsp; "
        "<strong>D&eacute;lai de paiement:</strong> %d jours"
        "</p>"

        "<h3 style=\"margin:16px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">Index Compteur</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr style=\"background:#f0f4f8;text-align:left;\"><th>Ancien Index</th><th>Nouvel Index</th><th>Diff&eacute;rence Index</th><th>Consommation</th></tr>"
        "<tr><td>%d</td><td>%d</td><td>%d</td><td>%.2f</td></tr>"
        "</table>"

        "<h3 style=\"margin:18px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">D&eacute;tail par Tranche</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr style=\"background:#f0f4f8;text-align:left;\"><th>Tranche</th><th>Eau (t*_w)</th><th>Assainissement (t*_s)</th></tr>"
        "<tr><td>Tranche 1 (T1)</td><td>%.2f</td><td>%.2f</td></tr>"
        "<tr><td>Tranche 2 (T2)</td><td>%.2f</td><td>%.2f</td></tr>"
        "<tr><td>Tranche 3 (T3)</td><td>%.2f</td><td>%.2f</td></tr>"
        "<tr><td>Tranche 4 (T4)</td><td>%.2f</td><td>%.2f</td></tr>"
        "</table>"

        "<h3 style=\"margin:18px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">Co&ucirc;ts, Redevances, HT, TVA &amp; Total TTC</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr><td>Co&ucirc;t Eau</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Co&ucirc;t Assainissement</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Redevance Eau Fixe</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Redevance Assainissement Fixe</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Frais de Gestion</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Redevance Qualit&eacute; Eau</td><td align=\"right\">%.2f</td></tr>"
        "<tr><td>Redevance &Eacute;conomie Eau</td><td align=\"right\">%.2f</td></tr>"
        "<tr style=\"background:#fafbfc;\"><td><strong>Total HT</strong></td><td align=\"right\"><strong>%.2f</strong></td></tr>"
        "<tr><td>TVA 9%%</td><td align=\"right\">%.2f</td></tr>"
        "<tr style=\"background:#e8f1ff;font-size:15px;\">"
        "<td><strong>Total &agrave; payer (TTC)</strong></td>"
        "<td align=\"right\"><strong>%.2f</strong></td>"
        "</tr>"
        "</table>"
        "</div></body></html>",
        water_bill->client_id,
        water_bill->facture_id,
        water_bill->counter_id,
        water_bill->delay,
        water_bill->old_water_index,
        water_bill->new_water_index,
        index_diff,
        water_bill->consumption,
        water_bill->t1_w, water_bill->t1_s,
        water_bill->t2_w, water_bill->t2_s,
        water_bill->t3_w, water_bill->t3_s,
        water_bill->t4_w, water_bill->t4_s,
        water_bill->water_cost,
        water_bill->sanitation_cost,
        water_bill->fixed_water_fee,
        water_bill->fixed_sanitation_fee,
        water_bill->management_fee,
        water_bill->water_quality_fee,
        water_bill->water_economy_fee,
        water_bill->ht,
        water_bill->tva9,
        water_bill->ttc
    );

    return html;
}
char* build_int_phone_bill_html(InternetPhoneBill bill) {
    int needed = snprintf(
        NULL, 0,
        "<!DOCTYPE html>"
        "<html><body style=\"font-family:Arial,Helvetica,sans-serif;color:#222;background:#f5f7fa;padding:20px;\">"
        "<div style=\"max-width:680px;margin:0 auto;background:#ffffff;border:1px solid #dde3ea;border-radius:6px;padding:24px;\">"
        "<h2 style=\"margin:0 0 8px 0;color:#0b5ed7;\">Facture Internet &amp; T&eacute;l&eacute;phone Fixe</h2>"
        "<p style=\"margin:0 0 18px 0;color:#555;font-size:14px;\">"
        "<strong>Client ID:</strong> %d &nbsp;|&nbsp; "
        "<strong>Facture ID:</strong> #%d"
        "</p>"

        "<h3 style=\"margin:16px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">Abonnement Internet</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr style=\"background:#f0f4f8;text-align:left;\"><th>Type</th><th>D&eacute;bit</th><th>Mois</th></tr>"
        "<tr><td>%s</td><td>%d Mbps</td><td>%d</td></tr>"
        "</table>"

        "<h3 style=\"margin:18px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">T&eacute;l&eacute;phone Fixe &amp; Minutes</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr style=\"background:#f0f4f8;text-align:left;\"><th>Offre</th><th>Mois</th><th>Local</th><th>International</th><th>Favori</th><th>M&ecirc;me Type</th></tr>"
        "<tr><td>%s</td><td>%d</td><td>%d min</td><td>%d min</td><td>%d min</td><td>%d min</td></tr>"
        "</table>"

        "<h3 style=\"margin:18px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">Co&ucirc;ts, TVA &amp; Total</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr><td>Montant Internet</td><td align=\"right\">%d</td></tr>"
        "<tr><td>TVA Internet (19%%)</td><td align=\"right\">%d</td></tr>"
        "<tr><td>Montant T&eacute;l&eacute;phone</td><td align=\"right\">%d</td></tr>"
        "<tr><td>TVA T&eacute;l&eacute;phone (19%%)</td><td align=\"right\">%d</td></tr>"
        "<tr style=\"background:#fafbfc;\"><td><strong>Total Hors TVA</strong></td><td align=\"right\"><strong>%d</strong></td></tr>"
        "<tr style=\"background:#e8f1ff;font-size:15px;\">"
        "<td><strong>Total TTC</strong></td>"
        "<td align=\"right\"><strong>%d</strong></td>"
        "</tr>"
        "</table>"
        "</div></body></html>",
        bill.client_id,
        bill.facture_id,
        bill.internet_type,
        bill.connection_speed,
        bill.internet_months,
        bill.phone_type,
        bill.phone_months,
        bill.local_minutes,
        bill.international_minutes,
        bill.favorite_minutes,
        bill.same_type_minutes,
        bill.internet_price,
        bill.internet_tva,
        bill.phone_price,
        bill.phone_tva,
        bill.total_price,
        bill.total_price_tva
    );

    if (needed < 0) {
        fprintf(stderr, "\033[31m[-] Failed to measure internet/phone bill HTML size\033[0m\n");
        return NULL;
    }

    char* html = (char*)malloc((size_t)needed + 1);
    if (!html) {
        fprintf(stderr, "\033[31m[-] Failed to allocate internet/phone bill HTML memory\033[0m\n");
        return NULL;
    }

    snprintf(
        html, (size_t)needed + 1,
        "<!DOCTYPE html>"
        "<html><body style=\"font-family:Arial,Helvetica,sans-serif;color:#222;background:#f5f7fa;padding:20px;\">"
        "<div style=\"max-width:680px;margin:0 auto;background:#ffffff;border:1px solid #dde3ea;border-radius:6px;padding:24px;\">"
        "<h2 style=\"margin:0 0 8px 0;color:#0b5ed7;\">Facture Internet &amp; T&eacute;l&eacute;phone Fixe</h2>"
        "<p style=\"margin:0 0 18px 0;color:#555;font-size:14px;\">"
        "<strong>Client ID:</strong> %d &nbsp;|&nbsp; "
        "<strong>Facture ID:</strong> #%d"
        "</p>"

        "<h3 style=\"margin:16px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">Abonnement Internet</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr style=\"background:#f0f4f8;text-align:left;\"><th>Type</th><th>D&eacute;bit</th><th>Mois</th></tr>"
        "<tr><td>%s</td><td>%d Mbps</td><td>%d</td></tr>"
        "</table>"

        "<h3 style=\"margin:18px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">T&eacute;l&eacute;phone Fixe &amp; Minutes</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr style=\"background:#f0f4f8;text-align:left;\"><th>Offre</th><th>Mois</th><th>Local</th><th>International</th><th>Favori</th><th>M&ecirc;me Type</th></tr>"
        "<tr><td>%s</td><td>%d</td><td>%d min</td><td>%d min</td><td>%d min</td><td>%d min</td></tr>"
        "</table>"

        "<h3 style=\"margin:18px 0 8px 0;border-bottom:1px solid #e5e9ef;padding-bottom:4px;\">Co&ucirc;ts, TVA &amp; Total</h3>"
        "<table width=\"100%%\" cellpadding=\"6\" cellspacing=\"0\" style=\"border-collapse:collapse;font-size:13px;\">"
        "<tr><td>Montant Internet</td><td align=\"right\">%d</td></tr>"
        "<tr><td>TVA Internet (19%%)</td><td align=\"right\">%d</td></tr>"
        "<tr><td>Montant T&eacute;l&eacute;phone</td><td align=\"right\">%d</td></tr>"
        "<tr><td>TVA T&eacute;l&eacute;phone (19%%)</td><td align=\"right\">%d</td></tr>"
        "<tr style=\"background:#fafbfc;\"><td><strong>Total Hors TVA</strong></td><td align=\"right\"><strong>%d</strong></td></tr>"
        "<tr style=\"background:#e8f1ff;font-size:15px;\">"
        "<td><strong>Total TTC</strong></td>"
        "<td align=\"right\"><strong>%d</strong></td>"
        "</tr>"
        "</table>"
        "</div></body></html>",
        bill.client_id,
        bill.facture_id,
        bill.internet_type,
        bill.connection_speed,
        bill.internet_months,
        bill.phone_type,
        bill.phone_months,
        bill.local_minutes,
        bill.international_minutes,
        bill.favorite_minutes,
        bill.same_type_minutes,
        bill.internet_price,
        bill.internet_tva,
        bill.phone_price,
        bill.phone_tva,
        bill.total_price,
        bill.total_price_tva
    );

    return html;
}