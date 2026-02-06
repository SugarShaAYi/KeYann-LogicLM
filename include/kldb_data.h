// kldb_data.h - 数据区结构定义
#ifndef KLDB_DATA_H
#define KLDB_DATA_H

#include "kldb_common.h"

#pragma pack(push, 1)

// ==================== Type1: 分离存储结构 ====================
// 用于只存储事实或只存储规则的文件

typedef struct KldbSeparateData{
    // 数据段基本信息
    uint64_t data_offset;          // 数据段在文件中的偏移
    uint64_t data_size;            // 数据段大小
    uint64_t item_count;           // 项目数量
    
    // 根据content_type不同，这个结构体后面跟着：
    // 1. 如果是事实：KldbFactEntry数组
    // 2. 如果是规则：KldbRuleEntry数组
    // 3. 字符串表：StringEntry数组 + 字符串数据
} KldbSeparateData;

// ==================== Type2: 单一存储结构 ====================
// 用于同时存储事实、规则、字符串表的文件

typedef struct KldbSingleData{
    // 事实段
    uint64_t fact_offset;
    uint64_t fact_size;
    uint64_t fact_count;
    
    // 规则段
    uint64_t rule_offset;
    uint64_t rule_size;
    uint64_t rule_count;
    
    // 字符串表段
    uint64_t string_offset;
    uint64_t string_size;
    uint64_t string_count;
} KldbSingleData;

// ==================== Type3: 链式存储结构 ====================
// 用于存储多个数据单元的文件

// 数据表条目（描述每个数据单元）
typedef struct KldbDataTableEntry{
    uint64_t unit_id;              // 单元ID
    uint8_t  unit_type;            // 单元类型（1=分离，2=单一）
    uint8_t  content_type;         // 内容类型
    uint16_t flags;                // 标志位
    
    uint64_t unit_offset;          // 单元在文件中的偏移
    uint64_t unit_size;            // 单元大小
    
    // 单元内的数据描述（根据unit_type不同）
    union {
        KldbSeparateData separate; // 如果是分离单元
        KldbSingleData   single;   // 如果是单一单元
    } data;
    
    uint32_t unit_crc32;           // 单元的CRC32
    uint32_t reserved;
} KldbDataTableEntry;

// ==================== 共享的数据条目结构 ====================

// 字符串表条目
typedef struct StringEntry{
    uint64_t string_id;            // 字符串ID
    uint64_t data_offset;          // 字符串数据偏移（在字符串段内）
    uint64_t data_length;          // 字符串长度
    uint8_t  type;                 // 类型：0=普通，1=谓词，2=变量
    uint8_t  arity;                // 元数（对于谓词）
} StringEntry;

// 事实条目
typedef struct KldbFactEntry{
    uint64_t fact_id;              // 事实ID
    uint64_t predicate_id;         // 谓词ID（指向字符串表）
    uint32_t argument_count;       // 参数个数
    uint32_t flags;                // 标志位
    // 紧接着：uint64_t arguments[argument_count];
} KldbFactEntry;

// 规则条目
typedef struct KldbRuleEntry{
    uint64_t rule_id;              // 规则ID
    uint64_t head_predicate_id;    // 头部谓词ID
    uint32_t condition_count;      // 条件个数
    uint32_t flags;                // 标志位
    // 紧接着：uint64_t conditions[condition_count];
} KldbRuleEntry;

#pragma pack(pop)
#endif // KLDB_DATA_H