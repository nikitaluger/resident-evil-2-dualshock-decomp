extern s32 g_sinCosTable[];
/**
 * Builds a 3x3 fixed-point rotation matrix from three Euler angles (via the rte_rot484_body
 * sine/cosine lookup) and returns the matrix pointer.
 */
void *buildRotationMatrix(void *angles, void *matrix) {
    void *result;
    rte_rot484_body(angles, matrix, result);
    return result;
}
