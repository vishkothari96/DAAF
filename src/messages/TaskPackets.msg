//
// One-hop task off-load request / result
//

import inet.common.packet.chunk.Chunk;

class TaskRequest extends inet::FieldsChunk
{
    uint32_t taskId;
    uint32_t dataSizeB;   // bytes to process
    double   estFlops;    // GFlop required
}

class TaskResult extends inet::FieldsChunk
{
    uint32_t taskId;
    bool     success;
    string    resultData;
}
