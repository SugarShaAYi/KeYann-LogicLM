// kldb_common.h - 共享定义
#ifndef KLDB_COMMON_H
#define KLDB_COMMON_H

#include <stdint.h>
#include <string.h>
#include <stdbool.h>

// 强制1字节对齐（所有kldb文件使用相同的对齐方式）
#pragma pack(push, 1)

// 魔数定义
#define KLDB_MAGIC "KLDB"
#define KLDB_MAGIC_LEN 4

// 版本
uint32_t version = 0x00000001; // 版本号

// 文件类型（对应你的3种类型）
typedef enum KldbFileType{
    KLDB_TYPE_SEPARATE = 1,  // Type1: 分离存储（只含事实/规则中的一种）
    KLDB_TYPE_SINGLE   = 2,  // Type2: 单一存储（事实+规则）
    KLDB_TYPE_CHAINED  = 3,  // Type3: 链式存储（多个数据单元）
} KldbFileType;

// 内容类型
typedef enum KldbContentType{
    KLDB_CONTENT_UNKNOWN = 0,
    KLDB_CONTENT_FACTS   = 1,
    KLDB_CONTENT_RULES   = 2,
    KLDB_CONTENT_MIXED   = 3,
} KldbContentType;

// 简单的辅助函数
static inline void kldb_set_magic(char magic[KLDB_MAGIC_LEN]) {
    memcpy(magic, KLDB_MAGIC, KLDB_MAGIC_LEN);
}

static inline bool kldb_check_magic(const char magic[KLDB_MAGIC_LEN]) {
    return magic[0] == 'K' &&
           magic[1] == 'L' &&
           magic[2] == 'D' &&
           magic[3] == 'B';
}

// 极客模式
typedef struct KLDB_ExtremeHeader{
    uint64_t ex_string_table_offset;    // 极端字符串表的起始偏移
    uint64_t ex_string_table_size_high; // 极端字符串表的大小（高64位）（Byte）
    uint64_t ex_string_table_size_mid;  // 极端字符串表的大小（中64位）（Byte）
    uint64_t ex_string_table_size_low;  // 极端字符串表的大小（低64位）（Byte）
    // 高中低64位仅用于支持那些极客的极端性能测试（可存6291456TB），实际应用中不应该会用到。
    // 若采用极端字符串表，则必须使用所有字段表示其大小，否则视为无效。
    // 同时除魔数，版本号外，其他验证如CRC32，SHA3-512等内容均省略以便于腾出空间
    //（怎么可能啊，哪个文件系统能支持啊）
    // 不需要的话完全可以忽略高中低64位，只使用string_table_size字段。其他视情况使用。
} KLDB_ExtremeHeader;

#pragma pack(pop)
#endif // KLDB_COMMON_H