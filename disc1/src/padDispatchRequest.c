void padTransferCmd45(void *arg0);
void padTransferCmd4C(void *arg0, u8 arg1);
void padTransferCmd47(void *arg0, u8 arg1);

/**
 * Dispatches the pad port's pending request: type 2 cancels the transfer,
 * type 3 queues a 0x4C transfer carrying the byte at 0xE4, and type 4 queues
 * a 0x47 transfer carrying the byte at 0x47.
 */
void padDispatchRequest(PadRequestView *port) {
    u8 request;

    request = port->request;
    switch (request) {
    case 2:
        padTransferCmd45(port);
        break;
    case 3:
        padTransferCmd4C(port, (s8)port->argE4);
        break;
    case 4:
        padTransferCmd47(port, (s8)port->arg47);
        break;
    }
}
