#define _CRT_SECURE_NO_WARNINGS
#include "MailSender.h"

#include <curl/curl.h>
#include <stdio.h>
#include <string.h>

static void set_error(char* errbuf, size_t errbuf_size, const char* message) {
    if (errbuf && errbuf_size > 0) {
        snprintf(errbuf, errbuf_size, "%s", message ? message : "Unknown error");
    }
}

static size_t count_null_terminated(const char* const* list) {
    size_t count = 0;
    if (!list) {
        return 0;
    }
    while (list[count] != NULL) {
        count++;
    }
    return count;
}

/*
 * Builds a MIME body part for text, HTML, or multipart/alternative (both text + HTML).
 * Returns 0 on success, -1 on failure.
 */
static int attach_body(CURL* curl, curl_mime* root_mime, const MailMessage* msg) {
    int has_text = (msg->text_body != NULL && msg->text_body[0] != '\0');
    int has_html = (msg->html_body != NULL && msg->html_body[0] != '\0');

    if (!has_text && !has_html) {
        curl_mimepart* part = curl_mime_addpart(root_mime);
        if (!part) return -1;
        curl_mime_data(part, "", CURL_ZERO_TERMINATED);
        curl_mime_type(part, "text/plain; charset=UTF-8");
        return 0;
    }

    if (has_text && has_html) {
        /* Both text and HTML: wrap them in a nested multipart/alternative part */
        curl_mime* alt_mime = curl_mime_init(curl);
        curl_mimepart* alt_part = curl_mime_addpart(root_mime);
        curl_mimepart* text_part;
        curl_mimepart* html_part;

        if (!alt_mime || !alt_part) {
            if (alt_mime) curl_mime_free(alt_mime);
            return -1;
        }

        text_part = curl_mime_addpart(alt_mime);
        if (!text_part) {
            curl_mime_free(alt_mime);
            return -1;
        }
        curl_mime_data(text_part, msg->text_body, CURL_ZERO_TERMINATED);
        curl_mime_type(text_part, "text/plain; charset=UTF-8");

        html_part = curl_mime_addpart(alt_mime);
        if (!html_part) {
            curl_mime_free(alt_mime);
            return -1;
        }
        curl_mime_data(html_part, msg->html_body, CURL_ZERO_TERMINATED);
        curl_mime_type(html_part, "text/html; charset=UTF-8");

        if (curl_mime_subparts(alt_part, alt_mime) != CURLE_OK) {
            curl_mime_free(alt_mime);
            return -1;
        }
        return 0;
    }

    /* Single body format: HTML only or plain text only */
    {
        curl_mimepart* part = curl_mime_addpart(root_mime);
        if (!part) return -1;

        if (has_html) {
            curl_mime_data(part, msg->html_body, CURL_ZERO_TERMINATED);
            curl_mime_type(part, "text/html; charset=UTF-8");
        }
        else {
            curl_mime_data(part, msg->text_body, CURL_ZERO_TERMINATED);
            curl_mime_type(part, "text/plain; charset=UTF-8");
        }
    }

    return 0;
}

static int attach_files(curl_mime* root_mime, const MailMessage* msg, char* errbuf, size_t errbuf_size) {
    size_t count = (msg->file_count > 0) ? msg->file_count : count_null_terminated(msg->files);

    for (size_t i = 0; i < count; i++) {
        const char* path = msg->files[i];
        curl_mimepart* part;
        CURLcode res;

        if (!path || path[0] == '\0') {
            continue;
        }

        part = curl_mime_addpart(root_mime);
        if (!part) {
            set_error(errbuf, errbuf_size, "Failed to create MIME part for attachment");
            return -1;
        }

        res = curl_mime_filedata(part, path);
        if (res != CURLE_OK) {
            snprintf(errbuf ? errbuf : (char[1]) { 0 }, errbuf ? errbuf_size : 0,
                "Failed to attach file '%s': %s", path, curl_easy_strerror(res));
            return -1;
        }

        curl_mime_encoder(part, "base64");
    }

    return 0;
}

int SendMail(const MailMessage* msg, char* errbuf, size_t errbuf_size) {
    CURL* curl = NULL;
    CURLcode res = CURLE_FAILED_INIT;
    struct curl_slist* recipients = NULL;
    struct curl_slist* headers = NULL;
    curl_mime* mime = NULL;
    char curl_err[CURL_ERROR_SIZE];
    char subject_header[1024];
    size_t to_count;
    int status = -1;

    curl_err[0] = '\0';

    if (!msg || !msg->smtp_url || !msg->from || !msg->to) {
        set_error(errbuf, errbuf_size, "Missing required fields (smtp_url, from, or to)");
        return -1;
    }

    to_count = (msg->to_count > 0) ? msg->to_count : count_null_terminated(msg->to);
    if (to_count == 0) {
        set_error(errbuf, errbuf_size, "At least one recipient is required");
        return -1;
    }

    curl = curl_easy_init();
    if (!curl) {
        set_error(errbuf, errbuf_size, "Failed to initialize libcurl");
        return -1;
    }

    curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, curl_err);
    curl_easy_setopt(curl, CURLOPT_URL, msg->smtp_url);
    curl_easy_setopt(curl, CURLOPT_MAIL_FROM, msg->from);

    if (msg->username && msg->username[0] != '\0') {
        curl_easy_setopt(curl, CURLOPT_USERNAME, msg->username);
    }
    if (msg->password && msg->password[0] != '\0') {
        curl_easy_setopt(curl, CURLOPT_PASSWORD, msg->password);
    }

    if (msg->use_ssl) {
        curl_easy_setopt(curl, CURLOPT_USE_SSL, (long)CURLUSESSL_ALL);
    }

    if (msg->timeout_seconds > 0) {
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, msg->timeout_seconds);
    }

    for (size_t i = 0; i < to_count; i++) {
        if (msg->to[i] && msg->to[i][0] != '\0') {
            recipients = curl_slist_append(recipients, msg->to[i]);
            if (!recipients) {
                set_error(errbuf, errbuf_size, "Failed to allocate recipient list");
                goto cleanup;
            }
        }
    }
    curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

    /* Standard mail headers */
    if (msg->subject && msg->subject[0] != '\0') {
        snprintf(subject_header, sizeof(subject_header), "Subject: %s", msg->subject);
        headers = curl_slist_append(headers, subject_header);
        if (!headers) {
            set_error(errbuf, errbuf_size, "Failed to allocate Subject header");
            goto cleanup;
        }
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    }

    /* Build MIME payload (body + optional file attachments) */
    mime = curl_mime_init(curl);
    if (!mime) {
        set_error(errbuf, errbuf_size, "Failed to initialize MIME structure");
        goto cleanup;
    }

    if (attach_body(curl, mime, msg) != 0) {
        set_error(errbuf, errbuf_size, "Failed to build email body");
        goto cleanup;
    }

    if (attach_files(mime, msg, errbuf, errbuf_size) != 0) {
        goto cleanup;
    }

    curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);

    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        if (curl_err[0] != '\0') {
            set_error(errbuf, errbuf_size, curl_err);
        }
        else {
            set_error(errbuf, errbuf_size, curl_easy_strerror(res));
        }
        goto cleanup;
    }

    status = 0;

cleanup:
    if (mime) {
        curl_mime_free(mime);
    }
    if (headers) {
        curl_slist_free_all(headers);
    }
    if (recipients) {
        curl_slist_free_all(recipients);
    }
    if (curl) {
        curl_easy_cleanup(curl);
    }
    return status;
}