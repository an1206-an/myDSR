//
// Generated file, do not edit! Created by opp_msgtool 6.4 from inet/routing/myDSR/myDSRControlPackets.msg.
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
#include "myDSRControlPackets_m.h"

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


template<typename T>
std::string toStringIfPrintable(const T& t) {
    if constexpr (omnetpp::internal::is_printable<T>::value) {
        std::ostringstream os;
        os << t;
        return os.str();
    }
    return omnetpp::cClassDescriptor::UNPRINTABLE;
}

template<typename T>
bool fromStringIfExtractable(T& t, const char *s) {
    if constexpr (omnetpp::internal::is_extractable<T>::value) {
        std::istringstream is(s);
        is >> t;
        return true;
    }
    return false;
}

namespace inet {
namespace dsr {

Register_Enum(inet::dsr::DsrControlPacketType, (inet::dsr::DsrControlPacketType::RREQ, inet::dsr::DsrControlPacketType::RREP, inet::dsr::DsrControlPacketType::RERR));

Register_Class(DsrControlPacket)

DsrControlPacket::DsrControlPacket() : ::inet::FieldsChunk()
{
}

DsrControlPacket::DsrControlPacket(const DsrControlPacket& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

DsrControlPacket::~DsrControlPacket()
{
}

DsrControlPacket& DsrControlPacket::operator=(const DsrControlPacket& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void DsrControlPacket::copy(const DsrControlPacket& other)
{
    this->type = other.type;
}

void DsrControlPacket::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->type);
}

void DsrControlPacket::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->type);
}

DsrControlPacketType DsrControlPacket::getType() const
{
    return this->type;
}

void DsrControlPacket::setType(DsrControlPacketType type)
{
    handleChange();
    this->type = type;
}

class DsrControlPacketDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_type,
    };
  public:
    DsrControlPacketDescriptor();
    virtual ~DsrControlPacketDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual std::string getValueAsString(omnetpp::any_ptr object) const override;
    virtual void setValueAsString(omnetpp::any_ptr object, const char *value) const override;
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

Register_ClassDescriptor(DsrControlPacketDescriptor)

DsrControlPacketDescriptor::DsrControlPacketDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(inet::dsr::DsrControlPacket)), "inet::FieldsChunk")
{
    propertyNames = nullptr;
}

DsrControlPacketDescriptor::~DsrControlPacketDescriptor()
{
    delete[] propertyNames;
}

bool DsrControlPacketDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<DsrControlPacket *>(obj)!=nullptr;
}

const char **DsrControlPacketDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *DsrControlPacketDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

std::string DsrControlPacketDescriptor::getValueAsString(omnetpp::any_ptr object) const
{
    DsrControlPacket *pp = omnetpp::fromAnyPtr<DsrControlPacket>(object); (void)pp;
    return ((cObject*)pp)->str();
}

void DsrControlPacketDescriptor::setValueAsString(omnetpp::any_ptr object, const char *value) const
{
    DsrControlPacket *pp = omnetpp::fromAnyPtr<DsrControlPacket>(object); (void)pp;
    if (!fromStringIfExtractable(*pp, value))
        cClassDescriptor::setValueAsString(object, value);
}

int DsrControlPacketDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 1+base->getFieldCount() : 1;
}

unsigned int DsrControlPacketDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        0,    // FIELD_type
    };
    return (field >= 0 && field < 1) ? fieldTypeFlags[field] : 0;
}

const char *DsrControlPacketDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "type",
    };
    return (field >= 0 && field < 1) ? fieldNames[field] : nullptr;
}

int DsrControlPacketDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "type") == 0) return baseIndex + 0;
    return base ? base->findField(fieldName) : -1;
}

const char *DsrControlPacketDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "inet::dsr::DsrControlPacketType",    // FIELD_type
    };
    return (field >= 0 && field < 1) ? fieldTypeStrings[field] : nullptr;
}

const char **DsrControlPacketDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        case FIELD_type: {
            static const char *names[] = { "enum",  nullptr };
            return names;
        }
        default: return nullptr;
    }
}

const char *DsrControlPacketDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        case FIELD_type:
            if (!strcmp(propertyName, "enum")) return "inet::dsr::DsrControlPacketType";
            return nullptr;
        default: return nullptr;
    }
}

int DsrControlPacketDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    DsrControlPacket *pp = omnetpp::fromAnyPtr<DsrControlPacket>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void DsrControlPacketDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrControlPacket *pp = omnetpp::fromAnyPtr<DsrControlPacket>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'DsrControlPacket'", field);
    }
}

const char *DsrControlPacketDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    DsrControlPacket *pp = omnetpp::fromAnyPtr<DsrControlPacket>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string DsrControlPacketDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    DsrControlPacket *pp = omnetpp::fromAnyPtr<DsrControlPacket>(object); (void)pp;
    switch (field) {
        case FIELD_type: return enum2string(static_cast<int>(pp->getType()), "inet::dsr::DsrControlPacketType");
        default: return "";
    }
}

void DsrControlPacketDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrControlPacket *pp = omnetpp::fromAnyPtr<DsrControlPacket>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DsrControlPacket'", field);
    }
}

omnetpp::cValue DsrControlPacketDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    DsrControlPacket *pp = omnetpp::fromAnyPtr<DsrControlPacket>(object); (void)pp;
    switch (field) {
        case FIELD_type: return static_cast<int>(pp->getType());
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'DsrControlPacket' as cValue -- field index out of range?", field);
    }
}

void DsrControlPacketDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrControlPacket *pp = omnetpp::fromAnyPtr<DsrControlPacket>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DsrControlPacket'", field);
    }
}

const char *DsrControlPacketDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr DsrControlPacketDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    DsrControlPacket *pp = omnetpp::fromAnyPtr<DsrControlPacket>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void DsrControlPacketDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrControlPacket *pp = omnetpp::fromAnyPtr<DsrControlPacket>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DsrControlPacket'", field);
    }
}

Register_Class(DsrRreq)

DsrRreq::DsrRreq() : ::inet::dsr::DsrControlPacket()
{
}

DsrRreq::DsrRreq(const DsrRreq& other) : ::inet::dsr::DsrControlPacket(other)
{
    copy(other);
}

DsrRreq::~DsrRreq()
{
    delete [] this->routeAddresses;
}

DsrRreq& DsrRreq::operator=(const DsrRreq& other)
{
    if (this == &other) return *this;
    ::inet::dsr::DsrControlPacket::operator=(other);
    copy(other);
    return *this;
}

void DsrRreq::copy(const DsrRreq& other)
{
    this->rreqId = other.rreqId;
    this->targetAddress = other.targetAddress;
    this->srcAddress = other.srcAddress;
    delete [] this->routeAddresses;
    this->routeAddresses = (other.routeAddresses_arraysize==0) ? nullptr : new ::inet::L3Address[other.routeAddresses_arraysize];
    routeAddresses_arraysize = other.routeAddresses_arraysize;
    for (size_t i = 0; i < routeAddresses_arraysize; i++) {
        this->routeAddresses[i] = other.routeAddresses[i];
    }
}

void DsrRreq::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::dsr::DsrControlPacket::parsimPack(b);
    doParsimPacking(b,this->rreqId);
    doParsimPacking(b,this->targetAddress);
    doParsimPacking(b,this->srcAddress);
    b->pack(routeAddresses_arraysize);
    doParsimArrayPacking(b,this->routeAddresses,routeAddresses_arraysize);
}

void DsrRreq::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::dsr::DsrControlPacket::parsimUnpack(b);
    doParsimUnpacking(b,this->rreqId);
    doParsimUnpacking(b,this->targetAddress);
    doParsimUnpacking(b,this->srcAddress);
    delete [] this->routeAddresses;
    b->unpack(routeAddresses_arraysize);
    if (routeAddresses_arraysize == 0) {
        this->routeAddresses = nullptr;
    } else {
        this->routeAddresses = new ::inet::L3Address[routeAddresses_arraysize];
        doParsimArrayUnpacking(b,this->routeAddresses,routeAddresses_arraysize);
    }
}

uint32_t DsrRreq::getRreqId() const
{
    return this->rreqId;
}

void DsrRreq::setRreqId(uint32_t rreqId)
{
    handleChange();
    this->rreqId = rreqId;
}

const ::inet::L3Address& DsrRreq::getTargetAddress() const
{
    return this->targetAddress;
}

void DsrRreq::setTargetAddress(const ::inet::L3Address& targetAddress)
{
    handleChange();
    this->targetAddress = targetAddress;
}

const ::inet::L3Address& DsrRreq::getSrcAddress() const
{
    return this->srcAddress;
}

void DsrRreq::setSrcAddress(const ::inet::L3Address& srcAddress)
{
    handleChange();
    this->srcAddress = srcAddress;
}

size_t DsrRreq::getRouteAddressesArraySize() const
{
    return routeAddresses_arraysize;
}

const ::inet::L3Address& DsrRreq::getRouteAddresses(size_t k) const
{
    if (k >= routeAddresses_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)routeAddresses_arraysize, (unsigned long)k);
    return this->routeAddresses[k];
}

void DsrRreq::setRouteAddressesArraySize(size_t newSize)
{
    handleChange();
    ::inet::L3Address *routeAddresses2 = (newSize==0) ? nullptr : new ::inet::L3Address[newSize];
    size_t minSize = routeAddresses_arraysize < newSize ? routeAddresses_arraysize : newSize;
    for (size_t i = 0; i < minSize; i++)
        routeAddresses2[i] = this->routeAddresses[i];
    delete [] this->routeAddresses;
    this->routeAddresses = routeAddresses2;
    routeAddresses_arraysize = newSize;
}

void DsrRreq::setRouteAddresses(size_t k, const ::inet::L3Address& routeAddresses)
{
    if (k >= routeAddresses_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)routeAddresses_arraysize, (unsigned long)k);
    handleChange();
    this->routeAddresses[k] = routeAddresses;
}

void DsrRreq::insertRouteAddresses(size_t k, const ::inet::L3Address& routeAddresses)
{
    if (k > routeAddresses_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)routeAddresses_arraysize, (unsigned long)k);
    handleChange();
    size_t newSize = routeAddresses_arraysize + 1;
    ::inet::L3Address *routeAddresses2 = new ::inet::L3Address[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        routeAddresses2[i] = this->routeAddresses[i];
    routeAddresses2[k] = routeAddresses;
    for (i = k + 1; i < newSize; i++)
        routeAddresses2[i] = this->routeAddresses[i-1];
    delete [] this->routeAddresses;
    this->routeAddresses = routeAddresses2;
    routeAddresses_arraysize = newSize;
}

void DsrRreq::appendRouteAddresses(const ::inet::L3Address& routeAddresses)
{
    insertRouteAddresses(routeAddresses_arraysize, routeAddresses);
}

void DsrRreq::eraseRouteAddresses(size_t k)
{
    if (k >= routeAddresses_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)routeAddresses_arraysize, (unsigned long)k);
    handleChange();
    size_t newSize = routeAddresses_arraysize - 1;
    ::inet::L3Address *routeAddresses2 = (newSize == 0) ? nullptr : new ::inet::L3Address[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        routeAddresses2[i] = this->routeAddresses[i];
    for (i = k; i < newSize; i++)
        routeAddresses2[i] = this->routeAddresses[i+1];
    delete [] this->routeAddresses;
    this->routeAddresses = routeAddresses2;
    routeAddresses_arraysize = newSize;
}

class DsrRreqDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_rreqId,
        FIELD_targetAddress,
        FIELD_srcAddress,
        FIELD_routeAddresses,
    };
  public:
    DsrRreqDescriptor();
    virtual ~DsrRreqDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual std::string getValueAsString(omnetpp::any_ptr object) const override;
    virtual void setValueAsString(omnetpp::any_ptr object, const char *value) const override;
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

Register_ClassDescriptor(DsrRreqDescriptor)

DsrRreqDescriptor::DsrRreqDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(inet::dsr::DsrRreq)), "inet::dsr::DsrControlPacket")
{
    propertyNames = nullptr;
}

DsrRreqDescriptor::~DsrRreqDescriptor()
{
    delete[] propertyNames;
}

bool DsrRreqDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<DsrRreq *>(obj)!=nullptr;
}

const char **DsrRreqDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *DsrRreqDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

std::string DsrRreqDescriptor::getValueAsString(omnetpp::any_ptr object) const
{
    DsrRreq *pp = omnetpp::fromAnyPtr<DsrRreq>(object); (void)pp;
    return ((cObject*)pp)->str();
}

void DsrRreqDescriptor::setValueAsString(omnetpp::any_ptr object, const char *value) const
{
    DsrRreq *pp = omnetpp::fromAnyPtr<DsrRreq>(object); (void)pp;
    if (!fromStringIfExtractable(*pp, value))
        cClassDescriptor::setValueAsString(object, value);
}

int DsrRreqDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 4+base->getFieldCount() : 4;
}

unsigned int DsrRreqDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_rreqId
        0,    // FIELD_targetAddress
        0,    // FIELD_srcAddress
        FD_ISARRAY | FD_ISRESIZABLE,    // FIELD_routeAddresses
    };
    return (field >= 0 && field < 4) ? fieldTypeFlags[field] : 0;
}

const char *DsrRreqDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "rreqId",
        "targetAddress",
        "srcAddress",
        "routeAddresses",
    };
    return (field >= 0 && field < 4) ? fieldNames[field] : nullptr;
}

int DsrRreqDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "rreqId") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "targetAddress") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "srcAddress") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "routeAddresses") == 0) return baseIndex + 3;
    return base ? base->findField(fieldName) : -1;
}

const char *DsrRreqDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint32_t",    // FIELD_rreqId
        "inet::L3Address",    // FIELD_targetAddress
        "inet::L3Address",    // FIELD_srcAddress
        "inet::L3Address",    // FIELD_routeAddresses
    };
    return (field >= 0 && field < 4) ? fieldTypeStrings[field] : nullptr;
}

const char **DsrRreqDescriptor::getFieldPropertyNames(int field) const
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

const char *DsrRreqDescriptor::getFieldProperty(int field, const char *propertyName) const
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

int DsrRreqDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    DsrRreq *pp = omnetpp::fromAnyPtr<DsrRreq>(object); (void)pp;
    switch (field) {
        case FIELD_routeAddresses: return pp->getRouteAddressesArraySize();
        default: return 0;
    }
}

void DsrRreqDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrRreq *pp = omnetpp::fromAnyPtr<DsrRreq>(object); (void)pp;
    switch (field) {
        case FIELD_routeAddresses: pp->setRouteAddressesArraySize(size); break;
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'DsrRreq'", field);
    }
}

const char *DsrRreqDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    DsrRreq *pp = omnetpp::fromAnyPtr<DsrRreq>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string DsrRreqDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    DsrRreq *pp = omnetpp::fromAnyPtr<DsrRreq>(object); (void)pp;
    switch (field) {
        case FIELD_rreqId: return ulong2string(pp->getRreqId());
        case FIELD_targetAddress: return pp->getTargetAddress().str();
        case FIELD_srcAddress: return pp->getSrcAddress().str();
        case FIELD_routeAddresses: return pp->getRouteAddresses(i).str();
        default: return "";
    }
}

void DsrRreqDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrRreq *pp = omnetpp::fromAnyPtr<DsrRreq>(object); (void)pp;
    switch (field) {
        case FIELD_rreqId: pp->setRreqId(string2ulong(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DsrRreq'", field);
    }
}

omnetpp::cValue DsrRreqDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    DsrRreq *pp = omnetpp::fromAnyPtr<DsrRreq>(object); (void)pp;
    switch (field) {
        case FIELD_rreqId: return (omnetpp::intval_t)(pp->getRreqId());
        case FIELD_targetAddress: return omnetpp::toAnyPtr(&pp->getTargetAddress()); break;
        case FIELD_srcAddress: return omnetpp::toAnyPtr(&pp->getSrcAddress()); break;
        case FIELD_routeAddresses: return omnetpp::toAnyPtr(&pp->getRouteAddresses(i)); break;
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'DsrRreq' as cValue -- field index out of range?", field);
    }
}

void DsrRreqDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrRreq *pp = omnetpp::fromAnyPtr<DsrRreq>(object); (void)pp;
    switch (field) {
        case FIELD_rreqId: pp->setRreqId(omnetpp::checked_int_cast<uint32_t>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DsrRreq'", field);
    }
}

const char *DsrRreqDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr DsrRreqDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    DsrRreq *pp = omnetpp::fromAnyPtr<DsrRreq>(object); (void)pp;
    switch (field) {
        case FIELD_targetAddress: return omnetpp::toAnyPtr(&pp->getTargetAddress()); break;
        case FIELD_srcAddress: return omnetpp::toAnyPtr(&pp->getSrcAddress()); break;
        case FIELD_routeAddresses: return omnetpp::toAnyPtr(&pp->getRouteAddresses(i)); break;
        default: return omnetpp::any_ptr(nullptr);
    }
}

void DsrRreqDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrRreq *pp = omnetpp::fromAnyPtr<DsrRreq>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DsrRreq'", field);
    }
}

Register_Class(DsrRrep)

DsrRrep::DsrRrep() : ::inet::dsr::DsrControlPacket()
{
}

DsrRrep::DsrRrep(const DsrRrep& other) : ::inet::dsr::DsrControlPacket(other)
{
    copy(other);
}

DsrRrep::~DsrRrep()
{
    delete [] this->routeAddresses;
}

DsrRrep& DsrRrep::operator=(const DsrRrep& other)
{
    if (this == &other) return *this;
    ::inet::dsr::DsrControlPacket::operator=(other);
    copy(other);
    return *this;
}

void DsrRrep::copy(const DsrRrep& other)
{
    this->destAddr = other.destAddr;
    this->srcAddress = other.srcAddress;
    delete [] this->routeAddresses;
    this->routeAddresses = (other.routeAddresses_arraysize==0) ? nullptr : new ::inet::L3Address[other.routeAddresses_arraysize];
    routeAddresses_arraysize = other.routeAddresses_arraysize;
    for (size_t i = 0; i < routeAddresses_arraysize; i++) {
        this->routeAddresses[i] = other.routeAddresses[i];
    }
}

void DsrRrep::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::dsr::DsrControlPacket::parsimPack(b);
    doParsimPacking(b,this->destAddr);
    doParsimPacking(b,this->srcAddress);
    b->pack(routeAddresses_arraysize);
    doParsimArrayPacking(b,this->routeAddresses,routeAddresses_arraysize);
}

void DsrRrep::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::dsr::DsrControlPacket::parsimUnpack(b);
    doParsimUnpacking(b,this->destAddr);
    doParsimUnpacking(b,this->srcAddress);
    delete [] this->routeAddresses;
    b->unpack(routeAddresses_arraysize);
    if (routeAddresses_arraysize == 0) {
        this->routeAddresses = nullptr;
    } else {
        this->routeAddresses = new ::inet::L3Address[routeAddresses_arraysize];
        doParsimArrayUnpacking(b,this->routeAddresses,routeAddresses_arraysize);
    }
}

const ::inet::L3Address& DsrRrep::getDestAddr() const
{
    return this->destAddr;
}

void DsrRrep::setDestAddr(const ::inet::L3Address& destAddr)
{
    handleChange();
    this->destAddr = destAddr;
}

const ::inet::L3Address& DsrRrep::getSrcAddress() const
{
    return this->srcAddress;
}

void DsrRrep::setSrcAddress(const ::inet::L3Address& srcAddress)
{
    handleChange();
    this->srcAddress = srcAddress;
}

size_t DsrRrep::getRouteAddressesArraySize() const
{
    return routeAddresses_arraysize;
}

const ::inet::L3Address& DsrRrep::getRouteAddresses(size_t k) const
{
    if (k >= routeAddresses_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)routeAddresses_arraysize, (unsigned long)k);
    return this->routeAddresses[k];
}

void DsrRrep::setRouteAddressesArraySize(size_t newSize)
{
    handleChange();
    ::inet::L3Address *routeAddresses2 = (newSize==0) ? nullptr : new ::inet::L3Address[newSize];
    size_t minSize = routeAddresses_arraysize < newSize ? routeAddresses_arraysize : newSize;
    for (size_t i = 0; i < minSize; i++)
        routeAddresses2[i] = this->routeAddresses[i];
    delete [] this->routeAddresses;
    this->routeAddresses = routeAddresses2;
    routeAddresses_arraysize = newSize;
}

void DsrRrep::setRouteAddresses(size_t k, const ::inet::L3Address& routeAddresses)
{
    if (k >= routeAddresses_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)routeAddresses_arraysize, (unsigned long)k);
    handleChange();
    this->routeAddresses[k] = routeAddresses;
}

void DsrRrep::insertRouteAddresses(size_t k, const ::inet::L3Address& routeAddresses)
{
    if (k > routeAddresses_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)routeAddresses_arraysize, (unsigned long)k);
    handleChange();
    size_t newSize = routeAddresses_arraysize + 1;
    ::inet::L3Address *routeAddresses2 = new ::inet::L3Address[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        routeAddresses2[i] = this->routeAddresses[i];
    routeAddresses2[k] = routeAddresses;
    for (i = k + 1; i < newSize; i++)
        routeAddresses2[i] = this->routeAddresses[i-1];
    delete [] this->routeAddresses;
    this->routeAddresses = routeAddresses2;
    routeAddresses_arraysize = newSize;
}

void DsrRrep::appendRouteAddresses(const ::inet::L3Address& routeAddresses)
{
    insertRouteAddresses(routeAddresses_arraysize, routeAddresses);
}

void DsrRrep::eraseRouteAddresses(size_t k)
{
    if (k >= routeAddresses_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)routeAddresses_arraysize, (unsigned long)k);
    handleChange();
    size_t newSize = routeAddresses_arraysize - 1;
    ::inet::L3Address *routeAddresses2 = (newSize == 0) ? nullptr : new ::inet::L3Address[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        routeAddresses2[i] = this->routeAddresses[i];
    for (i = k; i < newSize; i++)
        routeAddresses2[i] = this->routeAddresses[i+1];
    delete [] this->routeAddresses;
    this->routeAddresses = routeAddresses2;
    routeAddresses_arraysize = newSize;
}

class DsrRrepDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_destAddr,
        FIELD_srcAddress,
        FIELD_routeAddresses,
    };
  public:
    DsrRrepDescriptor();
    virtual ~DsrRrepDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual std::string getValueAsString(omnetpp::any_ptr object) const override;
    virtual void setValueAsString(omnetpp::any_ptr object, const char *value) const override;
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

Register_ClassDescriptor(DsrRrepDescriptor)

DsrRrepDescriptor::DsrRrepDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(inet::dsr::DsrRrep)), "inet::dsr::DsrControlPacket")
{
    propertyNames = nullptr;
}

DsrRrepDescriptor::~DsrRrepDescriptor()
{
    delete[] propertyNames;
}

bool DsrRrepDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<DsrRrep *>(obj)!=nullptr;
}

const char **DsrRrepDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *DsrRrepDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

std::string DsrRrepDescriptor::getValueAsString(omnetpp::any_ptr object) const
{
    DsrRrep *pp = omnetpp::fromAnyPtr<DsrRrep>(object); (void)pp;
    return ((cObject*)pp)->str();
}

void DsrRrepDescriptor::setValueAsString(omnetpp::any_ptr object, const char *value) const
{
    DsrRrep *pp = omnetpp::fromAnyPtr<DsrRrep>(object); (void)pp;
    if (!fromStringIfExtractable(*pp, value))
        cClassDescriptor::setValueAsString(object, value);
}

int DsrRrepDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 3+base->getFieldCount() : 3;
}

unsigned int DsrRrepDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        0,    // FIELD_destAddr
        0,    // FIELD_srcAddress
        FD_ISARRAY | FD_ISRESIZABLE,    // FIELD_routeAddresses
    };
    return (field >= 0 && field < 3) ? fieldTypeFlags[field] : 0;
}

const char *DsrRrepDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "destAddr",
        "srcAddress",
        "routeAddresses",
    };
    return (field >= 0 && field < 3) ? fieldNames[field] : nullptr;
}

int DsrRrepDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "destAddr") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "srcAddress") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "routeAddresses") == 0) return baseIndex + 2;
    return base ? base->findField(fieldName) : -1;
}

const char *DsrRrepDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "inet::L3Address",    // FIELD_destAddr
        "inet::L3Address",    // FIELD_srcAddress
        "inet::L3Address",    // FIELD_routeAddresses
    };
    return (field >= 0 && field < 3) ? fieldTypeStrings[field] : nullptr;
}

const char **DsrRrepDescriptor::getFieldPropertyNames(int field) const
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

const char *DsrRrepDescriptor::getFieldProperty(int field, const char *propertyName) const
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

int DsrRrepDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    DsrRrep *pp = omnetpp::fromAnyPtr<DsrRrep>(object); (void)pp;
    switch (field) {
        case FIELD_routeAddresses: return pp->getRouteAddressesArraySize();
        default: return 0;
    }
}

void DsrRrepDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrRrep *pp = omnetpp::fromAnyPtr<DsrRrep>(object); (void)pp;
    switch (field) {
        case FIELD_routeAddresses: pp->setRouteAddressesArraySize(size); break;
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'DsrRrep'", field);
    }
}

const char *DsrRrepDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    DsrRrep *pp = omnetpp::fromAnyPtr<DsrRrep>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string DsrRrepDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    DsrRrep *pp = omnetpp::fromAnyPtr<DsrRrep>(object); (void)pp;
    switch (field) {
        case FIELD_destAddr: return pp->getDestAddr().str();
        case FIELD_srcAddress: return pp->getSrcAddress().str();
        case FIELD_routeAddresses: return pp->getRouteAddresses(i).str();
        default: return "";
    }
}

void DsrRrepDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrRrep *pp = omnetpp::fromAnyPtr<DsrRrep>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DsrRrep'", field);
    }
}

omnetpp::cValue DsrRrepDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    DsrRrep *pp = omnetpp::fromAnyPtr<DsrRrep>(object); (void)pp;
    switch (field) {
        case FIELD_destAddr: return omnetpp::toAnyPtr(&pp->getDestAddr()); break;
        case FIELD_srcAddress: return omnetpp::toAnyPtr(&pp->getSrcAddress()); break;
        case FIELD_routeAddresses: return omnetpp::toAnyPtr(&pp->getRouteAddresses(i)); break;
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'DsrRrep' as cValue -- field index out of range?", field);
    }
}

void DsrRrepDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrRrep *pp = omnetpp::fromAnyPtr<DsrRrep>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DsrRrep'", field);
    }
}

const char *DsrRrepDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr DsrRrepDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    DsrRrep *pp = omnetpp::fromAnyPtr<DsrRrep>(object); (void)pp;
    switch (field) {
        case FIELD_destAddr: return omnetpp::toAnyPtr(&pp->getDestAddr()); break;
        case FIELD_srcAddress: return omnetpp::toAnyPtr(&pp->getSrcAddress()); break;
        case FIELD_routeAddresses: return omnetpp::toAnyPtr(&pp->getRouteAddresses(i)); break;
        default: return omnetpp::any_ptr(nullptr);
    }
}

void DsrRrepDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrRrep *pp = omnetpp::fromAnyPtr<DsrRrep>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DsrRrep'", field);
    }
}

Register_Class(DsrRerr)

DsrRerr::DsrRerr() : ::inet::dsr::DsrControlPacket()
{
}

DsrRerr::DsrRerr(const DsrRerr& other) : ::inet::dsr::DsrControlPacket(other)
{
    copy(other);
}

DsrRerr::~DsrRerr()
{
}

DsrRerr& DsrRerr::operator=(const DsrRerr& other)
{
    if (this == &other) return *this;
    ::inet::dsr::DsrControlPacket::operator=(other);
    copy(other);
    return *this;
}

void DsrRerr::copy(const DsrRerr& other)
{
    this->errorNodeAddress = other.errorNodeAddress;
    this->unreachableAddress = other.unreachableAddress;
}

void DsrRerr::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::dsr::DsrControlPacket::parsimPack(b);
    doParsimPacking(b,this->errorNodeAddress);
    doParsimPacking(b,this->unreachableAddress);
}

void DsrRerr::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::dsr::DsrControlPacket::parsimUnpack(b);
    doParsimUnpacking(b,this->errorNodeAddress);
    doParsimUnpacking(b,this->unreachableAddress);
}

const ::inet::L3Address& DsrRerr::getErrorNodeAddress() const
{
    return this->errorNodeAddress;
}

void DsrRerr::setErrorNodeAddress(const ::inet::L3Address& errorNodeAddress)
{
    handleChange();
    this->errorNodeAddress = errorNodeAddress;
}

const ::inet::L3Address& DsrRerr::getUnreachableAddress() const
{
    return this->unreachableAddress;
}

void DsrRerr::setUnreachableAddress(const ::inet::L3Address& unreachableAddress)
{
    handleChange();
    this->unreachableAddress = unreachableAddress;
}

class DsrRerrDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_errorNodeAddress,
        FIELD_unreachableAddress,
    };
  public:
    DsrRerrDescriptor();
    virtual ~DsrRerrDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual std::string getValueAsString(omnetpp::any_ptr object) const override;
    virtual void setValueAsString(omnetpp::any_ptr object, const char *value) const override;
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

Register_ClassDescriptor(DsrRerrDescriptor)

DsrRerrDescriptor::DsrRerrDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(inet::dsr::DsrRerr)), "inet::dsr::DsrControlPacket")
{
    propertyNames = nullptr;
}

DsrRerrDescriptor::~DsrRerrDescriptor()
{
    delete[] propertyNames;
}

bool DsrRerrDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<DsrRerr *>(obj)!=nullptr;
}

const char **DsrRerrDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *DsrRerrDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

std::string DsrRerrDescriptor::getValueAsString(omnetpp::any_ptr object) const
{
    DsrRerr *pp = omnetpp::fromAnyPtr<DsrRerr>(object); (void)pp;
    return ((cObject*)pp)->str();
}

void DsrRerrDescriptor::setValueAsString(omnetpp::any_ptr object, const char *value) const
{
    DsrRerr *pp = omnetpp::fromAnyPtr<DsrRerr>(object); (void)pp;
    if (!fromStringIfExtractable(*pp, value))
        cClassDescriptor::setValueAsString(object, value);
}

int DsrRerrDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 2+base->getFieldCount() : 2;
}

unsigned int DsrRerrDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        0,    // FIELD_errorNodeAddress
        0,    // FIELD_unreachableAddress
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *DsrRerrDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "errorNodeAddress",
        "unreachableAddress",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int DsrRerrDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "errorNodeAddress") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "unreachableAddress") == 0) return baseIndex + 1;
    return base ? base->findField(fieldName) : -1;
}

const char *DsrRerrDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "inet::L3Address",    // FIELD_errorNodeAddress
        "inet::L3Address",    // FIELD_unreachableAddress
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **DsrRerrDescriptor::getFieldPropertyNames(int field) const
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

const char *DsrRerrDescriptor::getFieldProperty(int field, const char *propertyName) const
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

int DsrRerrDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    DsrRerr *pp = omnetpp::fromAnyPtr<DsrRerr>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void DsrRerrDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrRerr *pp = omnetpp::fromAnyPtr<DsrRerr>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'DsrRerr'", field);
    }
}

const char *DsrRerrDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    DsrRerr *pp = omnetpp::fromAnyPtr<DsrRerr>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string DsrRerrDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    DsrRerr *pp = omnetpp::fromAnyPtr<DsrRerr>(object); (void)pp;
    switch (field) {
        case FIELD_errorNodeAddress: return pp->getErrorNodeAddress().str();
        case FIELD_unreachableAddress: return pp->getUnreachableAddress().str();
        default: return "";
    }
}

void DsrRerrDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrRerr *pp = omnetpp::fromAnyPtr<DsrRerr>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DsrRerr'", field);
    }
}

omnetpp::cValue DsrRerrDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    DsrRerr *pp = omnetpp::fromAnyPtr<DsrRerr>(object); (void)pp;
    switch (field) {
        case FIELD_errorNodeAddress: return omnetpp::toAnyPtr(&pp->getErrorNodeAddress()); break;
        case FIELD_unreachableAddress: return omnetpp::toAnyPtr(&pp->getUnreachableAddress()); break;
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'DsrRerr' as cValue -- field index out of range?", field);
    }
}

void DsrRerrDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrRerr *pp = omnetpp::fromAnyPtr<DsrRerr>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DsrRerr'", field);
    }
}

const char *DsrRerrDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr DsrRerrDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    DsrRerr *pp = omnetpp::fromAnyPtr<DsrRerr>(object); (void)pp;
    switch (field) {
        case FIELD_errorNodeAddress: return omnetpp::toAnyPtr(&pp->getErrorNodeAddress()); break;
        case FIELD_unreachableAddress: return omnetpp::toAnyPtr(&pp->getUnreachableAddress()); break;
        default: return omnetpp::any_ptr(nullptr);
    }
}

void DsrRerrDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    DsrRerr *pp = omnetpp::fromAnyPtr<DsrRerr>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DsrRerr'", field);
    }
}

}  // namespace dsr
}  // namespace inet

namespace omnetpp {

}  // namespace omnetpp

