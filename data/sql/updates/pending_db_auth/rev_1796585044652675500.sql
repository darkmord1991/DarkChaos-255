-- Random playerbot accounts were created with RandomBotRandomPassword = 0, so each one's password is its own
-- account name, and anyone who can reach the authserver could log in as any bot. The option is now 1, which only
-- covers accounts created from now on. Lock every existing bot account to 127.0.0.1: the authserver rejects a
-- locked account from any other address (WOW_FAIL_LOCKED_ENFORCED), and bots never log in through the authserver.
UPDATE `account` SET `locked` = 1, `last_ip` = '127.0.0.1' WHERE `username` LIKE 'RNDBOT%';
