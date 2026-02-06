// kldb_h.h - KeYann逻辑数据库文件定义
#ifndef KLDB_FORMAT_H
#define KLDB_FORMAT_H

#define KLDB_MAGIC "KLDB"

#include <stdint.h>
#include "kldb_common.h"

#pragma pack(push,1)
typedef struct KLDB_Header{
    char magic[4]; // 存储4个字符的魔数标识文件类型，必须为"KLDB"
    uint64_t version; // 版本号，如00.00.00.01（小数点实际写入时省略）
    uint64_t data_blake3[4]; // 数据区的BLAKE3校验值
    uint16_t file_type;    /*
    高8位，文件类型，1表示分离存储，2表示单一存储，3表示链式存储
    低8位，内容类型，1表示仅事实，2表示仅规则，3表示混合
    */ 
    uint64_t total_file_size; // 整个文件的大小（Byte）
    uint64_t header_sha3_512[8]; // 本结构体到此字段前的SHA3-512校验值
    
    // 数据区描述表偏移（用于Type3的链式存储）
    uint64_t data_table_offset;
    uint64_t data_table_size;

    uint64_t creation_timestamp_win[2]; // 高精度的文件创建时间（采用类Windows时间戳）
    // 高64位用于存储更大范围的时间，低64位用于存储更精确的时间。
    // 具体划分详见“高精度时间格式.md”
} KLDB_Header;

typedef struct KLDB_Data{
    uint64_t data_section_offset; // 数据区的起始偏移
} KLDB_Data;

typedef struct KLDB_SectionCRCs{
    uint32_t fact_crc32;
    uint32_t rule_crc32;
    uint32_t string_crc32;
}KLDB_SectionCRCs;

typedef struct KLDB_BackupHeader{
    char     magic[4];
    uint64_t version_b;
    uint64_t data_blake3_b[4];
    uint16_t file_type_b;
    uint64_t total_file_size_b;
    uint64_t header_sha3_512_b[8];    // 本结构体的SHA3-512哈希

    uint64_t data_section_offset;// 数据区的起始偏移
} KLDB_BackupHeader; // 备份头
#pragma pack(pop)
#endif // KLDB_FORMAT_H