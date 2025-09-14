//
// Generated file, do not edit! Created by opp_msgtool 6.1 from messages/HelloBeacon.msg.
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
#include "HelloBeacon_m.h"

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

Register_Class(HelloBeaconMessage)

HelloBeaconMessage::HelloBeaconMessage(const char *name) : ::veins::BaseFrame1609_4(name)
{
}

HelloBeaconMessage::HelloBeaconMessage(const HelloBeaconMessage& other) : ::veins::BaseFrame1609_4(other)
{
    copy(other);
}

HelloBeaconMessage::~HelloBeaconMessage()
{
}

HelloBeaconMessage& HelloBeaconMessage::operator=(const HelloBeaconMessage& other)
{
    if (this == &other) return *this;
    ::veins::BaseFrame1609_4::operator=(other);
    copy(other);
    return *this;
}

void HelloBeaconMessage::copy(const HelloBeaconMessage& other)
{
    this->seqNum = other.seqNum;
    this->nodeId = other.nodeId;
    this->cpuGHz = other.cpuGHz;
    this->position = other.position;
    this->velocity = other.velocity;
}

void HelloBeaconMessage::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::veins::BaseFrame1609_4::parsimPack(b);
    doParsimPacking(b,this->seqNum);
    doParsimPacking(b,this->nodeId);
    doParsimPacking(b,this->cpuGHz);
    doParsimPacking(b,this->position);
    doParsimPacking(b,this->velocity);
}

void HelloBeaconMessage::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::veins::BaseFrame1609_4::parsimUnpack(b);
    doParsimUnpacking(b,this->seqNum);
    doParsimUnpacking(b,this->nodeId);
    doParsimUnpacking(b,this->cpuGHz);
    doParsimUnpacking(b,this->position);
    doParsimUnpacking(b,this->velocity);
}

uint32_t HelloBeaconMessage::getSeqNum() const
{
    return this->seqNum;
}

void HelloBeaconMessage::setSeqNum(uint32_t seqNum)
{
    this->seqNum = seqNum;
}

const char * HelloBeaconMessage::getNodeId() const
{
    return this->nodeId.c_str();
}

void HelloBeaconMessage::setNodeId(const char * nodeId)
{
    this->nodeId = nodeId;
}

float HelloBeaconMessage::getCpuGHz() const
{
    return this->cpuGHz;
}

void HelloBeaconMessage::setCpuGHz(float cpuGHz)
{
    this->cpuGHz = cpuGHz;
}

const ::inet::Coord& HelloBeaconMessage::getPosition() const
{
    return this->position;
}

void HelloBeaconMessage::setPosition(const ::inet::Coord& position)
{
    this->position = position;
}

double HelloBeaconMessage::getVelocity() const
{
    return this->velocity;
}

void HelloBeaconMessage::setVelocity(double velocity)
{
    this->velocity = velocity;
}

class HelloBeaconMessageDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_seqNum,
        FIELD_nodeId,
        FIELD_cpuGHz,
        FIELD_position,
        FIELD_velocity,
    };
  public:
    HelloBeaconMessageDescriptor();
    virtual ~HelloBeaconMessageDescriptor();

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

Register_ClassDescriptor(HelloBeaconMessageDescriptor)

HelloBeaconMessageDescriptor::HelloBeaconMessageDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(veins::HelloBeaconMessage)), "veins::BaseFrame1609_4")
{
    propertyNames = nullptr;
}

HelloBeaconMessageDescriptor::~HelloBeaconMessageDescriptor()
{
    delete[] propertyNames;
}

bool HelloBeaconMessageDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<HelloBeaconMessage *>(obj)!=nullptr;
}

const char **HelloBeaconMessageDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *HelloBeaconMessageDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int HelloBeaconMessageDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 5+base->getFieldCount() : 5;
}

unsigned int HelloBeaconMessageDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_seqNum
        FD_ISEDITABLE,    // FIELD_nodeId
        FD_ISEDITABLE,    // FIELD_cpuGHz
        FD_ISCOMPOUND,    // FIELD_position
        FD_ISEDITABLE,    // FIELD_velocity
    };
    return (field >= 0 && field < 5) ? fieldTypeFlags[field] : 0;
}

const char *HelloBeaconMessageDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "seqNum",
        "nodeId",
        "cpuGHz",
        "position",
        "velocity",
    };
    return (field >= 0 && field < 5) ? fieldNames[field] : nullptr;
}

int HelloBeaconMessageDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "seqNum") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "nodeId") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "cpuGHz") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "position") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "velocity") == 0) return baseIndex + 4;
    return base ? base->findField(fieldName) : -1;
}

const char *HelloBeaconMessageDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint32_t",    // FIELD_seqNum
        "string",    // FIELD_nodeId
        "float",    // FIELD_cpuGHz
        "inet::Coord",    // FIELD_position
        "double",    // FIELD_velocity
    };
    return (field >= 0 && field < 5) ? fieldTypeStrings[field] : nullptr;
}

const char **HelloBeaconMessageDescriptor::getFieldPropertyNames(int field) const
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

const char *HelloBeaconMessageDescriptor::getFieldProperty(int field, const char *propertyName) const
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

int HelloBeaconMessageDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    HelloBeaconMessage *pp = omnetpp::fromAnyPtr<HelloBeaconMessage>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void HelloBeaconMessageDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    HelloBeaconMessage *pp = omnetpp::fromAnyPtr<HelloBeaconMessage>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'HelloBeaconMessage'", field);
    }
}

const char *HelloBeaconMessageDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    HelloBeaconMessage *pp = omnetpp::fromAnyPtr<HelloBeaconMessage>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string HelloBeaconMessageDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    HelloBeaconMessage *pp = omnetpp::fromAnyPtr<HelloBeaconMessage>(object); (void)pp;
    switch (field) {
        case FIELD_seqNum: return ulong2string(pp->getSeqNum());
        case FIELD_nodeId: return oppstring2string(pp->getNodeId());
        case FIELD_cpuGHz: return double2string(pp->getCpuGHz());
        case FIELD_position: return pp->getPosition().str();
        case FIELD_velocity: return double2string(pp->getVelocity());
        default: return "";
    }
}

void HelloBeaconMessageDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    HelloBeaconMessage *pp = omnetpp::fromAnyPtr<HelloBeaconMessage>(object); (void)pp;
    switch (field) {
        case FIELD_seqNum: pp->setSeqNum(string2ulong(value)); break;
        case FIELD_nodeId: pp->setNodeId((value)); break;
        case FIELD_cpuGHz: pp->setCpuGHz(string2double(value)); break;
        case FIELD_velocity: pp->setVelocity(string2double(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'HelloBeaconMessage'", field);
    }
}

omnetpp::cValue HelloBeaconMessageDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    HelloBeaconMessage *pp = omnetpp::fromAnyPtr<HelloBeaconMessage>(object); (void)pp;
    switch (field) {
        case FIELD_seqNum: return (omnetpp::intval_t)(pp->getSeqNum());
        case FIELD_nodeId: return pp->getNodeId();
        case FIELD_cpuGHz: return (double)(pp->getCpuGHz());
        case FIELD_position: return omnetpp::toAnyPtr(&pp->getPosition()); break;
        case FIELD_velocity: return pp->getVelocity();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'HelloBeaconMessage' as cValue -- field index out of range?", field);
    }
}

void HelloBeaconMessageDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    HelloBeaconMessage *pp = omnetpp::fromAnyPtr<HelloBeaconMessage>(object); (void)pp;
    switch (field) {
        case FIELD_seqNum: pp->setSeqNum(omnetpp::checked_int_cast<uint32_t>(value.intValue())); break;
        case FIELD_nodeId: pp->setNodeId(value.stringValue()); break;
        case FIELD_cpuGHz: pp->setCpuGHz(static_cast<float>(value.doubleValue())); break;
        case FIELD_velocity: pp->setVelocity(value.doubleValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'HelloBeaconMessage'", field);
    }
}

const char *HelloBeaconMessageDescriptor::getFieldStructName(int field) const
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

omnetpp::any_ptr HelloBeaconMessageDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    HelloBeaconMessage *pp = omnetpp::fromAnyPtr<HelloBeaconMessage>(object); (void)pp;
    switch (field) {
        case FIELD_position: return omnetpp::toAnyPtr(&pp->getPosition()); break;
        default: return omnetpp::any_ptr(nullptr);
    }
}

void HelloBeaconMessageDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    HelloBeaconMessage *pp = omnetpp::fromAnyPtr<HelloBeaconMessage>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'HelloBeaconMessage'", field);
    }
}

}  // namespace veins

namespace omnetpp {

}  // namespace omnetpp

