//
// Generated file, do not edit! Created by opp_msgtool 6.1 from messages/TaskRequestMessage.msg.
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
#include "TaskRequestMessage_m.h"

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

Register_Class(TaskRequestMessage)

TaskRequestMessage::TaskRequestMessage(const char *name, short kind) : ::veins::BaseFrame1609_4(name, kind)
{
}

TaskRequestMessage::TaskRequestMessage(const TaskRequestMessage& other) : ::veins::BaseFrame1609_4(other)
{
    copy(other);
}

TaskRequestMessage::~TaskRequestMessage()
{
}

TaskRequestMessage& TaskRequestMessage::operator=(const TaskRequestMessage& other)
{
    if (this == &other) return *this;
    ::veins::BaseFrame1609_4::operator=(other);
    copy(other);
    return *this;
}

void TaskRequestMessage::copy(const TaskRequestMessage& other)
{
    this->taskId = other.taskId;
    this->dataSizeB = other.dataSizeB;
    this->offloaderId = other.offloaderId;
    this->recipientId = other.recipientId;
    this->position = other.position;
    this->velocity = other.velocity;
    this->fragmentId = other.fragmentId;
    this->totalFragments = other.totalFragments;
    this->fragmentSizeB = other.fragmentSizeB;
    this->createdTime = other.createdTime;
}

void TaskRequestMessage::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::veins::BaseFrame1609_4::parsimPack(b);
    doParsimPacking(b,this->taskId);
    doParsimPacking(b,this->dataSizeB);
    doParsimPacking(b,this->offloaderId);
    doParsimPacking(b,this->recipientId);
    doParsimPacking(b,this->position);
    doParsimPacking(b,this->velocity);
    doParsimPacking(b,this->fragmentId);
    doParsimPacking(b,this->totalFragments);
    doParsimPacking(b,this->fragmentSizeB);
    doParsimPacking(b,this->createdTime);
}

void TaskRequestMessage::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::veins::BaseFrame1609_4::parsimUnpack(b);
    doParsimUnpacking(b,this->taskId);
    doParsimUnpacking(b,this->dataSizeB);
    doParsimUnpacking(b,this->offloaderId);
    doParsimUnpacking(b,this->recipientId);
    doParsimUnpacking(b,this->position);
    doParsimUnpacking(b,this->velocity);
    doParsimUnpacking(b,this->fragmentId);
    doParsimUnpacking(b,this->totalFragments);
    doParsimUnpacking(b,this->fragmentSizeB);
    doParsimUnpacking(b,this->createdTime);
}

uint32_t TaskRequestMessage::getTaskId() const
{
    return this->taskId;
}

void TaskRequestMessage::setTaskId(uint32_t taskId)
{
    this->taskId = taskId;
}

uint32_t TaskRequestMessage::getDataSizeB() const
{
    return this->dataSizeB;
}

void TaskRequestMessage::setDataSizeB(uint32_t dataSizeB)
{
    this->dataSizeB = dataSizeB;
}

int TaskRequestMessage::getOffloaderId() const
{
    return this->offloaderId;
}

void TaskRequestMessage::setOffloaderId(int offloaderId)
{
    this->offloaderId = offloaderId;
}

int TaskRequestMessage::getRecipientId() const
{
    return this->recipientId;
}

void TaskRequestMessage::setRecipientId(int recipientId)
{
    this->recipientId = recipientId;
}

const ::inet::Coord& TaskRequestMessage::getPosition() const
{
    return this->position;
}

void TaskRequestMessage::setPosition(const ::inet::Coord& position)
{
    this->position = position;
}

double TaskRequestMessage::getVelocity() const
{
    return this->velocity;
}

void TaskRequestMessage::setVelocity(double velocity)
{
    this->velocity = velocity;
}

int TaskRequestMessage::getFragmentId() const
{
    return this->fragmentId;
}

void TaskRequestMessage::setFragmentId(int fragmentId)
{
    this->fragmentId = fragmentId;
}

int TaskRequestMessage::getTotalFragments() const
{
    return this->totalFragments;
}

void TaskRequestMessage::setTotalFragments(int totalFragments)
{
    this->totalFragments = totalFragments;
}

int TaskRequestMessage::getFragmentSizeB() const
{
    return this->fragmentSizeB;
}

void TaskRequestMessage::setFragmentSizeB(int fragmentSizeB)
{
    this->fragmentSizeB = fragmentSizeB;
}

::omnetpp::simtime_t TaskRequestMessage::getCreatedTime() const
{
    return this->createdTime;
}

void TaskRequestMessage::setCreatedTime(::omnetpp::simtime_t createdTime)
{
    this->createdTime = createdTime;
}

class TaskRequestMessageDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_taskId,
        FIELD_dataSizeB,
        FIELD_offloaderId,
        FIELD_recipientId,
        FIELD_position,
        FIELD_velocity,
        FIELD_fragmentId,
        FIELD_totalFragments,
        FIELD_fragmentSizeB,
        FIELD_createdTime,
    };
  public:
    TaskRequestMessageDescriptor();
    virtual ~TaskRequestMessageDescriptor();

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

Register_ClassDescriptor(TaskRequestMessageDescriptor)

TaskRequestMessageDescriptor::TaskRequestMessageDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(veins::TaskRequestMessage)), "veins::BaseFrame1609_4")
{
    propertyNames = nullptr;
}

TaskRequestMessageDescriptor::~TaskRequestMessageDescriptor()
{
    delete[] propertyNames;
}

bool TaskRequestMessageDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<TaskRequestMessage *>(obj)!=nullptr;
}

const char **TaskRequestMessageDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *TaskRequestMessageDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int TaskRequestMessageDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 10+base->getFieldCount() : 10;
}

unsigned int TaskRequestMessageDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_taskId
        FD_ISEDITABLE,    // FIELD_dataSizeB
        FD_ISEDITABLE,    // FIELD_offloaderId
        FD_ISEDITABLE,    // FIELD_recipientId
        FD_ISCOMPOUND,    // FIELD_position
        FD_ISEDITABLE,    // FIELD_velocity
        FD_ISEDITABLE,    // FIELD_fragmentId
        FD_ISEDITABLE,    // FIELD_totalFragments
        FD_ISEDITABLE,    // FIELD_fragmentSizeB
        FD_ISEDITABLE,    // FIELD_createdTime
    };
    return (field >= 0 && field < 10) ? fieldTypeFlags[field] : 0;
}

const char *TaskRequestMessageDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "taskId",
        "dataSizeB",
        "offloaderId",
        "recipientId",
        "position",
        "velocity",
        "fragmentId",
        "totalFragments",
        "fragmentSizeB",
        "createdTime",
    };
    return (field >= 0 && field < 10) ? fieldNames[field] : nullptr;
}

int TaskRequestMessageDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "taskId") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "dataSizeB") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "offloaderId") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "recipientId") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "position") == 0) return baseIndex + 4;
    if (strcmp(fieldName, "velocity") == 0) return baseIndex + 5;
    if (strcmp(fieldName, "fragmentId") == 0) return baseIndex + 6;
    if (strcmp(fieldName, "totalFragments") == 0) return baseIndex + 7;
    if (strcmp(fieldName, "fragmentSizeB") == 0) return baseIndex + 8;
    if (strcmp(fieldName, "createdTime") == 0) return baseIndex + 9;
    return base ? base->findField(fieldName) : -1;
}

const char *TaskRequestMessageDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint32_t",    // FIELD_taskId
        "uint32_t",    // FIELD_dataSizeB
        "int",    // FIELD_offloaderId
        "int",    // FIELD_recipientId
        "inet::Coord",    // FIELD_position
        "double",    // FIELD_velocity
        "int",    // FIELD_fragmentId
        "int",    // FIELD_totalFragments
        "int",    // FIELD_fragmentSizeB
        "omnetpp::simtime_t",    // FIELD_createdTime
    };
    return (field >= 0 && field < 10) ? fieldTypeStrings[field] : nullptr;
}

const char **TaskRequestMessageDescriptor::getFieldPropertyNames(int field) const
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

const char *TaskRequestMessageDescriptor::getFieldProperty(int field, const char *propertyName) const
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

int TaskRequestMessageDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    TaskRequestMessage *pp = omnetpp::fromAnyPtr<TaskRequestMessage>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void TaskRequestMessageDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    TaskRequestMessage *pp = omnetpp::fromAnyPtr<TaskRequestMessage>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'TaskRequestMessage'", field);
    }
}

const char *TaskRequestMessageDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    TaskRequestMessage *pp = omnetpp::fromAnyPtr<TaskRequestMessage>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string TaskRequestMessageDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    TaskRequestMessage *pp = omnetpp::fromAnyPtr<TaskRequestMessage>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: return ulong2string(pp->getTaskId());
        case FIELD_dataSizeB: return ulong2string(pp->getDataSizeB());
        case FIELD_offloaderId: return long2string(pp->getOffloaderId());
        case FIELD_recipientId: return long2string(pp->getRecipientId());
        case FIELD_position: return pp->getPosition().str();
        case FIELD_velocity: return double2string(pp->getVelocity());
        case FIELD_fragmentId: return long2string(pp->getFragmentId());
        case FIELD_totalFragments: return long2string(pp->getTotalFragments());
        case FIELD_fragmentSizeB: return long2string(pp->getFragmentSizeB());
        case FIELD_createdTime: return simtime2string(pp->getCreatedTime());
        default: return "";
    }
}

void TaskRequestMessageDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    TaskRequestMessage *pp = omnetpp::fromAnyPtr<TaskRequestMessage>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: pp->setTaskId(string2ulong(value)); break;
        case FIELD_dataSizeB: pp->setDataSizeB(string2ulong(value)); break;
        case FIELD_offloaderId: pp->setOffloaderId(string2long(value)); break;
        case FIELD_recipientId: pp->setRecipientId(string2long(value)); break;
        case FIELD_velocity: pp->setVelocity(string2double(value)); break;
        case FIELD_fragmentId: pp->setFragmentId(string2long(value)); break;
        case FIELD_totalFragments: pp->setTotalFragments(string2long(value)); break;
        case FIELD_fragmentSizeB: pp->setFragmentSizeB(string2long(value)); break;
        case FIELD_createdTime: pp->setCreatedTime(string2simtime(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'TaskRequestMessage'", field);
    }
}

omnetpp::cValue TaskRequestMessageDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    TaskRequestMessage *pp = omnetpp::fromAnyPtr<TaskRequestMessage>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: return (omnetpp::intval_t)(pp->getTaskId());
        case FIELD_dataSizeB: return (omnetpp::intval_t)(pp->getDataSizeB());
        case FIELD_offloaderId: return pp->getOffloaderId();
        case FIELD_recipientId: return pp->getRecipientId();
        case FIELD_position: return omnetpp::toAnyPtr(&pp->getPosition()); break;
        case FIELD_velocity: return pp->getVelocity();
        case FIELD_fragmentId: return pp->getFragmentId();
        case FIELD_totalFragments: return pp->getTotalFragments();
        case FIELD_fragmentSizeB: return pp->getFragmentSizeB();
        case FIELD_createdTime: return pp->getCreatedTime().dbl();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'TaskRequestMessage' as cValue -- field index out of range?", field);
    }
}

void TaskRequestMessageDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    TaskRequestMessage *pp = omnetpp::fromAnyPtr<TaskRequestMessage>(object); (void)pp;
    switch (field) {
        case FIELD_taskId: pp->setTaskId(omnetpp::checked_int_cast<uint32_t>(value.intValue())); break;
        case FIELD_dataSizeB: pp->setDataSizeB(omnetpp::checked_int_cast<uint32_t>(value.intValue())); break;
        case FIELD_offloaderId: pp->setOffloaderId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_recipientId: pp->setRecipientId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_velocity: pp->setVelocity(value.doubleValue()); break;
        case FIELD_fragmentId: pp->setFragmentId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_totalFragments: pp->setTotalFragments(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_fragmentSizeB: pp->setFragmentSizeB(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_createdTime: pp->setCreatedTime(value.doubleValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'TaskRequestMessage'", field);
    }
}

const char *TaskRequestMessageDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        case FIELD_position: return omnetpp::opp_typename(typeid(::inet::Coord));
        default: return nullptr;
    };
}

omnetpp::any_ptr TaskRequestMessageDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    TaskRequestMessage *pp = omnetpp::fromAnyPtr<TaskRequestMessage>(object); (void)pp;
    switch (field) {
        case FIELD_position: return omnetpp::toAnyPtr(&pp->getPosition()); break;
        default: return omnetpp::any_ptr(nullptr);
    }
}

void TaskRequestMessageDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    TaskRequestMessage *pp = omnetpp::fromAnyPtr<TaskRequestMessage>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'TaskRequestMessage'", field);
    }
}

}  // namespace veins

namespace omnetpp {

}  // namespace omnetpp

