//
// Generated file, do not edit! Created by opp_msgtool 6.1 from messages/TaskResultMessage.msg.
//

// Disable warnings about unused variables, empty switch stmts, etc:
#ifdef _MSC_VER
#  pragma warning(disable:4101)
#  pragma warning(disable:4065)
#endif

#if defined(__clang__)
#  pragma clang diagnostic ignored "-Wshadow"
#  pragma clang diagnostic ignored "-Wconversion"
#  pragma clang diagnostic ignored "-Wunused-parameter"
#  pragma clang diagnostic ignored "-Wc++98-compat"
#  pragma clang diagnostic ignored "-Wunreachable-code-break"
#  pragma clang diagnostic ignored "-Wold-style-cast"
#elif defined(__GNUC__)
#  pragma GCC diagnostic ignored "-Wshadow"
#  pragma GCC diagnostic ignored "-Wconversion"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wold-style-cast"
#  pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#  pragma GCC diagnostic ignored "-Wfloat-conversion"
#endif

#include <iostream>
#include <sstream>
#include <memory>
#include <type_traits>
#include "TaskResultMessage_m.h"

namespace omnetpp {

// Template pack/unpack rules. They are declared *after* a1l type-specific pack functions for multiple reasons.
// They are in the omnetpp namespace, to allow them to be found by argument-dependent lookup via the cCommBuffer argument

// Packing/unpacking an std::vector
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<T,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++)
        doParsimPacking(buffer, v[i]);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<T,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++)
        doParsimUnpacking(buffer, v[i]);
}

// Packing/unpacking an std::list
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::list<T,A>& l)
{
    doParsimPacking(buffer, (int)l.size());
    for (typename std::list<T,A>::const_iterator it = l.begin(); it != l.end(); ++it)
        doParsimPacking(buffer, (T&)*it);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::list<T,A>& l)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        l.push_back(T());
        doParsimUnpacking(buffer, l.back());
    }
}

// Packing/unpacking an std::set
template<typename T, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::set<T,Tr,A>& s)
{
    doParsimPacking(buffer, (int)s.size());
    for (typename std::set<T,Tr,A>::const_iterator it = s.begin(); it != s.end(); ++it)
        doParsimPacking(buffer, *it);
}

template<typename T, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::set<T,Tr,A>& s)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        T x;
        doParsimUnpacking(buffer, x);
        s.insert(x);
    }
}

// Packing/unpacking an std::map
template<typename K, typename V, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::map<K,V,Tr,A>& m)
{
    doParsimPacking(buffer, (int)m.size());
    for (typename std::map<K,V,Tr,A>::const_iterator it = m.begin(); it != m.end(); ++it) {
        doParsimPacking(buffer, it->first);
        doParsimPacking(buffer, it->second);
    }
}

template<typename K, typename V, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::map<K,V,Tr,A>& m)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        K k; V v;
        doParsimUnpacking(buffer, k);
        doParsimUnpacking(buffer, v);
        m[k] = v;
    }
}

// Default pack/unpack function for arrays
template<typename T>
void doParsimArrayPacking(omnetpp::cCommBuffer *b, const T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimPacking(b, t[i]);
}

template<typename T>
void doParsimArrayUnpacking(omnetpp::cCommBuffer *b, T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimUnpacking(b, t[i]);
}

// Default rule to prevent compiler from choosing base class' doParsimPacking() function
template<typename T>
void doParsimPacking(omnetpp::cCommBuffer *, const T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimPacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

template<typename T>
void doParsimUnpacking(omnetpp::cCommBuffer *, T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimUnpacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

}  // namespace omnetpp

namespace veins {

Register_Class(TaskResultMessage)

TaskResultMessage::TaskResultMessage(const char *name, short kind) : ::veins::BaseFrame1609_4(name, kind)
{
}

TaskResultMessage::TaskResultMessage(const TaskResultMessage& other) : ::veins::BaseFrame1609_4(other)
{
    copy(other);
}

TaskResultMessage::~TaskResultMessage()
{
}

TaskResultMessage& TaskResultMessage::operator=(const TaskResultMessage& other)
{
    if (this == &other) return *this;
    ::veins::BaseFrame1609_4::operator=(other);
    copy(other);
    return *this;
}

void TaskResultMessage::copy(const TaskResultMessage& other)
{
    this->taskId = other.taskId;
    this->senderId = other.senderId;
    this->recipientId = other.recipientId;
    this->reqRxTime = other.reqRxTime;
    this->offloaderPosition = other.offloaderPosition;
    this->createdTime = other.createdTime;
    this->processedTime = other.processedTime;
    this->responseSentTime = other.responseSentTime;
}

void TaskResultMessage::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::veins::BaseFrame1609_4::parsimPack(b);
    doParsimPacking(b,this->taskId);
    doParsimPacking(b,this->senderId);
    doParsimPacking(b,this->recipientId);
    doParsimPacking(b,this->reqRxTime);
    doParsimPacking(b,this->offloaderPosition);
    doParsimPacking(b,this->createdTime);
    doParsimPacking(b,this->processedTime);
    doParsimPacking(b,this->responseSentTime);
}

void TaskResultMessage::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::veins::BaseFrame1609_4::parsimUnpack(b);
    doParsimUnpacking(b,this->taskId);
    doParsimUnpacking(b,this->senderId);
    doParsimUnpacking(b,this->recipientId);
    doParsimUnpacking(b,this->reqRxTime);
    doParsimUnpacking(b,this->offloaderPosition);
    doParsimUnpacking(b,this->createdTime);
    doParsimUnpacking(b,this->processedTime);
    doParsimUnpacking(b,this->responseSentTime);
}

uint32_t TaskResultMessage::getTaskId() const
{
    return this->taskId;
}

void TaskResultMessage::setTaskId(uint32_t taskId)
{
    this->taskId = taskId;
}

int TaskResultMessage::getSenderId() const
{
    return this->senderId;
}

void TaskResultMessage::setSenderId(int senderId)
{
    this->senderId = senderId;
}

int TaskResultMessage::getRecipientId() const
{
    return this->recipientId;
}

void TaskResultMessage::setRecipientId(int recipientId)
{
    this->recipientId = recipientId;
}

::omnetpp::simtime_t TaskResultMessage::getReqRxTime() const
{
    return this->reqRxTime;
}

void TaskResultMessage::setReqRxTime(::omnetpp::simtime_t reqRxTime)
{
    this->reqRxTime = reqRxTime;
}

const ::inet::Coord& TaskResultMessage::getOffloaderPosition() const
{
    return this->offloaderPosition;
}

void TaskResultMessage::setOffloaderPosition(const ::inet::Coord& offloaderPosition)
{
    this->offloaderPosition = offloaderPosition;
}

::omnetpp::simtime_t TaskResultMessage::getCreatedTime() const
{
    return this->createdTime;
}

void TaskResultMessage::setCreatedTime(::omnetpp::simtime_t createdTime)
{
    this->createdTime = createdTime;
}

::omnetpp::simtime_t TaskResultMessage::getProcessedTime() const
{
    return this->processedTime;
}

void TaskResultMessage::setProcessedTime(::omnetpp::simtime_t processedTime)
{
    this->processedTime = processedTime;
}

::omnetpp::simtime_t TaskResultMessage::getResponseSentTime() const
{
    return this->responseSentTime;
}

void TaskResultMessage::setResponseSentTime(::omnetpp::simtime_t responseSentTime)
{
    this->responseSentTime = responseSentTime;
}

class TaskResultMessageDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_taskId,
        FIELD_senderId,
        FIELD_recipientId,
        FIELD_reqRxTime,
        FIELD_offloaderPosition,
        FIELD_createdTime,
        FIELD_processedTime,
        FIELD_responseSentTime,
    };
  public:
    TaskResultMessageDescriptor();
    virtual ~TaskResultMessageDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(TaskResultMessageDescriptor)

TaskResultMessageDescriptor::TaskResultMessageDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(veins::TaskResultMessage)), "veins::BaseFrame1609_4")
{
    propertyNames = nullptr;
}

TaskResultMessageDescriptor::~TaskResultMessageDescriptor()
{
    delete[] propertyNames;
}

bool TaskResultMessageDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<TaskResultMessage *>(obj)!=nullptr;
}

const char **TaskResultMessageDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *TaskResultMessageDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int TaskResultMessageDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 8+base->getFieldCount() : 8;
}

unsigned int TaskResultMessageDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_taskId
        FD_ISEDITABLE,    // FIELD_senderId
        FD_ISEDITABLE,    // FIELD_recipientId
        FD_ISEDITABLE,    // FIELD_reqRxTime
        FD_ISCOMPOUND,    // FIELD_offloaderPosition
        FD_ISEDITABLE,    // FIELD_createdTime
        FD_ISEDITABLE,    // FIELD_processedTime
        FD_ISEDITABLE,    // FIELD_responseSentTime
    };
    return (field >= 0 && field < 8) ? fieldTypeFlags[field] : 0;
}

const char *TaskResultMessageDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "taskId",
        "senderId",
        "recipientId",
        "reqRxTime",
        "offloaderPosition",
        "createdTime",
        "processedTime",
        "responseSentTime",
    };
    return (field >= 0 && field < 8) ? fieldNames[field] : nullptr;
}

int TaskResultMessageDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "taskId") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "senderId") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "recipientId") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "reqRxTime") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "offloaderPosition") == 0) return baseIndex + 4;
    if (strcmp(fieldName, "createdTime") == 0) return baseIndex + 5;
    if (strcmp(fieldName, "processedTime") == 0) return baseIndex + 6;
    if (strcmp(fieldName, "responseSentTime") == 0) return baseIndex + 7;
    return base ? base->findField(fieldName) : -1;
}

const char *TaskResultMessageDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint32_t",    // FIELD_taskId
        "int",    // FIELD_senderId
        "int",    // FIELD_recipientId
        "omnetpp::simtime_t",    // FIELD_reqRxTime
        "inet::Coord",    // FIELD_offloaderPosition
        "omnetpp::simtime_t",    // FIELD_createdTime
        "omnetpp::simtime_t",    // FIELD_processedTime
        "omnetpp::simtime_t",    // FIELD_responseSentTime
    };
    return (field >= 0 && field < 8) ? fieldTypeStrings[field] : nullptr;
}

const char **TaskResultMessageDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *TaskResultMessageDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int TaskResultMessageDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    TaskResultMessage *pp = omnetpp::fromAnyPtr<TaskResultMessage>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void TaskResultMessageDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    TaskResultMessage *pp = omnetpp::fromAnyPtr<TaskResultMessage>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'TaskResultMessage'", field);
    }
}

const char *TaskResultMessageDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    TaskResultMessage *pp = omnetpp::fromAnyPtr<TaskResultMessage>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string TaskResultMessageDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    TaskResultMessage *pp = omnetpp::fromAnyPtr<TaskResultMessage>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: return ulong2string(pp->getTaskId());
        case FIELD_senderId: return long2string(pp->getSenderId());
        case FIELD_recipientId: return long2string(pp->getRecipientId());
        case FIELD_reqRxTime: return simtime2string(pp->getReqRxTime());
        case FIELD_offloaderPosition: return pp->getOffloaderPosition().str();
        case FIELD_createdTime: return simtime2string(pp->getCreatedTime());
        case FIELD_processedTime: return simtime2string(pp->getProcessedTime());
        case FIELD_responseSentTime: return simtime2string(pp->getResponseSentTime());
        default: return "";
    }
}

void TaskResultMessageDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    TaskResultMessage *pp = omnetpp::fromAnyPtr<TaskResultMessage>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: pp->setTaskId(string2ulong(value)); break;
        case FIELD_senderId: pp->setSenderId(string2long(value)); break;
        case FIELD_recipientId: pp->setRecipientId(string2long(value)); break;
        case FIELD_reqRxTime: pp->setReqRxTime(string2simtime(value)); break;
        case FIELD_createdTime: pp->setCreatedTime(string2simtime(value)); break;
        case FIELD_processedTime: pp->setProcessedTime(string2simtime(value)); break;
        case FIELD_responseSentTime: pp->setResponseSentTime(string2simtime(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'TaskResultMessage'", field);
    }
}

omnetpp::cValue TaskResultMessageDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    TaskResultMessage *pp = omnetpp::fromAnyPtr<TaskResultMessage>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: return (omnetpp::intval_t)(pp->getTaskId());
        case FIELD_senderId: return pp->getSenderId();
        case FIELD_recipientId: return pp->getRecipientId();
        case FIELD_reqRxTime: return pp->getReqRxTime().dbl();
        case FIELD_offloaderPosition: return omnetpp::toAnyPtr(&pp->getOffloaderPosition()); break;
        case FIELD_createdTime: return pp->getCreatedTime().dbl();
        case FIELD_processedTime: return pp->getProcessedTime().dbl();
        case FIELD_responseSentTime: return pp->getResponseSentTime().dbl();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'TaskResultMessage' as cValue -- field index out of range?", field);
    }
}

void TaskResultMessageDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    TaskResultMessage *pp = omnetpp::fromAnyPtr<TaskResultMessage>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: pp->setTaskId(omnetpp::checked_int_cast<uint32_t>(value.intValue())); break;
        case FIELD_senderId: pp->setSenderId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_recipientId: pp->setRecipientId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_reqRxTime: pp->setReqRxTime(value.doubleValue()); break;
        case FIELD_createdTime: pp->setCreatedTime(value.doubleValue()); break;
        case FIELD_processedTime: pp->setProcessedTime(value.doubleValue()); break;
        case FIELD_responseSentTime: pp->setResponseSentTime(value.doubleValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'TaskResultMessage'", field);
    }
}

const char *TaskResultMessageDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        case FIELD_offloaderPosition: return omnetpp::opp_typename(typeid(::inet::Coord));
        default: return nullptr;
    };
}

omnetpp::any_ptr TaskResultMessageDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    TaskResultMessage *pp = omnetpp::fromAnyPtr<TaskResultMessage>(object); (void)pp;
    switch (field) {
        case FIELD_offloaderPosition: return omnetpp::toAnyPtr(&pp->getOffloaderPosition()); break;
        default: return omnetpp::any_ptr(nullptr);
    }
}

void TaskResultMessageDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    TaskResultMessage *pp = omnetpp::fromAnyPtr<TaskResultMessage>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'TaskResultMessage'", field);
    }
}

}  // namespace veins

namespace omnetpp {

}  // namespace omnetpp

