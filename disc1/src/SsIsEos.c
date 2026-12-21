extern SeqChannel *gSeqChannelTable[];

unsigned char SsIsEos(short seqNo, short channel) {
    SeqChannel *pCh;

    pCh = gSeqChannelTable[seqNo];
    pCh += channel;
    return pCh->playMode;
}
