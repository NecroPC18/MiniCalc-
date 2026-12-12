//An external library for sending emails using libcurl. This is a simple wrapper around libcurl's SMTP functionality, allowing you to send emails with attachments and HTML content.
//By NightEclipsee. YOU WILL KNOW ME ON GITHUB!
#pragma once
#ifndef MAIL_SENDER_H
#define MAIL_SENDER_H

#include <stddef.h>

typedef struct {
    const char* smtp_url;      /* e.g., "smtps://smtp.example.com:465" or "smtp://smtp.example.com:587" */
    const char* username;       /* SMTP login username */
    const char* password;       /* SMTP login password or app password */
    const char* from;           /* Sender address, e.g., "sender@example.com" */
    const char* const* to;      /* NULL-terminated array of recipient email addresses */
    size_t to_count;            /* Number of recipients in `to` (or 0 to auto-count until NULL) */
    const char* subject;        /* Email subject line */
    const char* text_body;      /* Optional plain-text body (can be NULL if html_body is set) */
    const char* html_body;      /* Optional HTML body (can be NULL for plain text only) */
    const char* const* files;   /* Optional NULL-terminated array of file paths to attach */
    size_t file_count;          /* Number of files in `files` (or 0 to auto-count until NULL) */
    int use_ssl;                /* 1 = require TLS/SSL (recommended), 0 = plain/opportunistic */
    long timeout_seconds;       /* Optional transfer timeout in seconds (0 = libcurl default) */
} MailMessage;

/*
 * Sends an email described by `msg`.
 * Returns 0 on success, or a non-zero error code on failure.
 * If `errbuf` (size `errbuf_size`) is provided, a human-readable error message is written there.
 */
int SendMail(const MailMessage* msg, char* errbuf, size_t errbuf_size);

#endif /* MAIL_SENDER_H */