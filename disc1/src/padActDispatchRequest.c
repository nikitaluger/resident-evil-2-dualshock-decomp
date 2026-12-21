typedef struct {
    u8 pad0[0x46];
    u8 requestType;   /* 0x46: 2, 3 or 4 selects the handler */
    u8 requestArg;    /* 0x47: argument passed to the handler */
    u8 requestFlag;   /* 0x48: selects queue vs cancel for type 4 */
} PadPortRequest;

extern void padTransferCmd4C(PadPortRequest *, u8);
extern void padTransferCmd46(PadPortRequest *, u8);
extern void padTransferCmd47(PadPortRequest *, u8);
extern void padTransferCmd4B(PadPortRequest *);

/**
 * Pad-port request dispatcher (the unk14 callback installed by
 * padLoadActInfo): runs the handler for the queued request type. Types 2 and 3
 * queue a transfer with the request argument, and type 4 either queues one or
 * cancels it depending on the request flag.
 */
void padActDispatchRequest(PadPortRequest *req) {
    switch (req->requestType) {
    case 2:
        padTransferCmd4C(req, req->requestArg);
        break;
    case 3:
        padTransferCmd46(req, req->requestArg);
        break;
    case 4:
        if (req->requestFlag == 0) {
            padTransferCmd47(req, req->requestArg);
        } else {
            padTransferCmd4B(req);
        }
        break;
    }
}
