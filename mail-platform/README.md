# Rspamd for the mail platform

This branch adds only this folder. The C core and the upstream files stay as they are, so that
security fixes from upstream merge without conflicts.

```
sh mail-platform/build.sh
docker run -d --name mail-rspamd -v mail-rspamd-data:/var/lib/rspamd \
  -e RSPAMD_PASSWORD -e RSPAMD_REDIS_HOST=redis:6379 -e RSPAMD_REDIS_PASSWORD \
  -p 127.0.0.1:11333:11333 -p 127.0.0.1:11334:11334 mail-rspamd:local
```

| Port | Use |
|---|---|
| 11333 | Scans (`/checkv2`). No password. Keep it private. |
| 11334 | Training (`/learnspam`, `/learnham`), with the password. |

The mail server sends `Organization: <id>` with each request. The Bayes filter keeps separate
statistics for each value. It works for an organization after 50 spam and 50 good messages.

Off until the owner decides, because a commercial service needs a contract: DNS block lists (`rbl`) and
the public fuzzy storage. Both make a large difference to the share of spam that is found.
