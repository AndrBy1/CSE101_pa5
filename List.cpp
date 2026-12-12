//-----------------------------------------------------------------------------
// List.cpp
// Implementation file for List ADT
//-----------------------------------------------------------------------------
#include<iostream>
#include<string>
#include<stdexcept>
#include"List.h"


// Private Constructor --------------------------------------------------------

// Node constructor
List::Node::Node(ListElement x){
   data = x;
   next = nullptr;
   prev = nullptr;
}

// Class Constructors & Destructors -------------------------------------------
// Creates a new List in the empty state.
List::List(){
   frontDummy = nullptr;
   backDummy = frontDummy;
   beforeCursor = nullptr;
   afterCursor = frontDummy;
   pos_cursor = 0;
   num_elements = 0;
}

// Copy Constructor.
List::List(const List& L){
   // make this an empty List
   frontDummy = nullptr;
   backDummy = frontDummy;
   beforeCursor = nullptr;
   afterCursor = frontDummy;
   pos_cursor = 0;
   num_elements = 0;

   // load elements of Q into this List
   Node* N = L.frontDummy;
   while( N!=nullptr ){
      this->insertBefore(N->data);
      N = N->next;
   }
   // std::cout << "***called copy constructor: " << this->to_string() << std::endl;
}

// Destructor
List::~List(){
   clear();
}


// Access functions -----------------------------------------------------------

// Returns the length of List.
int List::length() const{
   return(num_elements);
}

ListElement List::front() const{
   if( num_elements==0 ){
      throw std::length_error("List: front(): empty List");
   }
   return(frontDummy->data);
}

ListElement List::back() const
{
   if( num_elements==0 ){
      throw std::length_error("List: back(): empty List");
   }
   return(backDummy->data);
}

// position()
// Returns the position of cursor in this List: 0 <= position() <= length().
int List::position() const
{
   if( num_elements < 0 ){
      throw std::range_error("List: position(): cursor out of bounds");
   }
   return(pos_cursor);
}

// peekNext()
// Returns the element after the cursor.
// pre: position()<length()
ListElement List::peekNext() const
{
   if( num_elements == 0 ){
      throw std::length_error("List: peekNext(): empty List");
   }
   if(position() >= length())
   {
      throw std::range_error("List: peekNext(): cursor at back");
   }
   return(afterCursor->data);
}

// peekPrev()
// Returns the element before the cursor.
// pre: position()>0
ListElement List::peekPrev() const
{
   if( num_elements == 0 ){
      throw std::length_error("List: peekPrev(): empty List");
   }
   if(position() <= 0)
   {
      throw std::range_error("List: peekPrev(): cursor at front");
   }
   return(beforeCursor->data);  
}

// Manipulation procedures ----------------------------------------------------
// clear()
// Deletes all elements in this List, setting it to the empty state.
void List::clear()
{
   moveFront();
   while(num_elements != 0)
   {
      eraseAfter();
   }
}

// moveFront()
// Moves cursor to position 0 in this List.
void List::moveFront()
{

   beforeCursor = nullptr;
   afterCursor = frontDummy;
   pos_cursor = 0;
}

// moveBack()
// Moves cursor to position length() in this List.
void List::moveBack()
{
   beforeCursor = backDummy;
   afterCursor = nullptr;
   pos_cursor = num_elements;
}

// moveNext()
// Advances cursor to next higher position. Returns the List element that
// was passed over. 
// pre: position()<length() 
ListElement List::moveNext()
{
   if(position() >= length())
   {
      throw std::range_error("List: moveNext(): cursor at back");
   }
   if(afterCursor->next != nullptr)
   {
      beforeCursor = afterCursor;
      afterCursor = afterCursor->next;
   }
   else
   {
      beforeCursor = afterCursor;
      afterCursor = nullptr;
   }

   pos_cursor++;
   return beforeCursor->data;
}

// movePrev()
// Advances cursor to next lower position. Returns the List element that
// was passed over. 
// pre: position()>0
ListElement List::movePrev()
{
   if(position() <= 0)
   {
      throw std::range_error("List: movePrev(): cursor at front");
   }
   if(beforeCursor->prev != nullptr)
   {
      afterCursor = beforeCursor;
      beforeCursor = beforeCursor->prev;
   }
   else
   {
      afterCursor = beforeCursor;
      beforeCursor = nullptr;
   }
   pos_cursor--;
   return afterCursor->data;
}

// insertAfter()
// Inserts x after cursor.
void List::insertAfter(ListElement x)
{
   Node* N = new Node(x);
   if( length() == 0)
   { 
      frontDummy = backDummy = N; 
   }
   else
   {
      if(afterCursor != nullptr)
      {
         N->next = afterCursor;
         afterCursor->prev = N;
      }
      if(beforeCursor != nullptr)
      {
         N->prev = beforeCursor;
         beforeCursor->next = N;
      }
      if(pos_cursor == length())
      {
         backDummy = N;
      }
      if(pos_cursor == 0)
      {
         frontDummy = N;
      }
   }
   afterCursor = N;
   num_elements++;
}

// insertBefore()
// Inserts x before cursor.
void List::insertBefore(ListElement x)
{
   Node* N = new Node(x);
   if( length() == 0)
   {
      frontDummy = backDummy = N;
   }
   else
   {
      if(beforeCursor != nullptr)
      {
         N->prev = beforeCursor;
         beforeCursor->next = N;
      }
      if(afterCursor != nullptr)
      {
         N->next = afterCursor;
         afterCursor->prev = N;
      }
      if(pos_cursor == length())
      {
         backDummy = N;
      }
      if(pos_cursor == 0)
      {
         frontDummy = N;
      }
      
   }
   beforeCursor = N;
   num_elements++;
   pos_cursor++;
}

// setAfter()
// Overwrites the List element after the cursor with x.
// pre: position()<length()
void List::setAfter(ListElement x)
{
   if(position() >= length())
   {
      throw std::range_error("List: setAfter(): cursor at back");
   }
   afterCursor->data = x;
   
}

// setBefore()
// Overwrites the List element before the cursor with x.
// pre: position()>0
void List::setBefore(ListElement x)
{
   if(position() <= 0)
   {
      throw std::range_error("List: setBefore(): cursor at front");
   }
   beforeCursor->data = x;
}

// eraseAfter()
// Deletes element after cursor.
// pre: position()<length()
void List::eraseAfter()
{
   if(position() >= length())
   {
      throw std::range_error("List: eraseAfter(): cursor at back");
   }
   Node* N = afterCursor;
   if(afterCursor == backDummy)
   {
      backDummy = beforeCursor;
      afterCursor = nullptr;
      if((beforeCursor != nullptr))
      {
         beforeCursor->next = afterCursor;
      }
   }
   else if(afterCursor != backDummy)
   {
      afterCursor = afterCursor->next;
      if(afterCursor->prev == frontDummy)
      {
         frontDummy = afterCursor;
      }
      afterCursor->prev = beforeCursor;
      if((beforeCursor != nullptr))
      {
         beforeCursor->next = afterCursor;
      }
   }
   num_elements--;
   delete N;
}

// eraseBefore()
// Deletes element before cursor.
// pre: position()>0
void List::eraseBefore()
{
   
   if(position() <= 0)
   {
      throw std::range_error("List: eraseBefore(): cursor at front");
   }
   Node* N = beforeCursor;
   if(beforeCursor == frontDummy)
   {
      frontDummy = afterCursor;
      beforeCursor = nullptr;
      if((afterCursor != nullptr))
      {
         afterCursor->prev = beforeCursor;
      }
   }
   else if(beforeCursor != frontDummy)
   {
      beforeCursor = beforeCursor->prev;
      if(beforeCursor->next == backDummy)
      {
         backDummy = beforeCursor;
      }
      beforeCursor->next = afterCursor;
      if((afterCursor != nullptr))
      {
         afterCursor->prev = beforeCursor;
      }
   }
   num_elements--;
   pos_cursor--;
   delete N;
}

// Other Functions ------------------------------------------------------------

// findNext()
// Starting from the current cursor position, performs a linear search (in 
// the direction front-to-back) for the first occurrence of element x. If x
// is found, places the cursor immediately after the found element, then 
// returns the final cursor position. If x is not found, places the cursor 
// at position length(), and returns -1. 
int List::findNext(ListElement x)
{
   while(position() != length())
   {
      if(moveNext() == x)
      {
         return pos_cursor;
      }
   }
   return -1;
}

// findPrev()
// Starting from the current cursor position, performs a linear search (in 
// the direction back-to-front) for the first occurrence of element x. If x
// is found, places the cursor immediately before the found element, then
// returns the final cursor position. If x is not found, places the cursor 
// at position 0, and returns -1. 
int List::findPrev(ListElement x)
{
   while(position() != 0)
   {
      if(movePrev() == x)
      {
         return pos_cursor;
      }
   }
   return -1;
}

// cleanup()
// Removes any repeated elements in this List, leaving only unique elements.
// The order of the remaining elements is obtained by retaining the frontmost 
// occurrance of each element, and removing all other occurances. The cursor 
// is not moved with respect to the retained elements, i.e. it lies between 
// the same two retained elements that it did before cleanup() was called.
void List::cleanup()
{
   if(length() < 2)
   {
      throw std::length_error("List: cleanup(): length() < 2");
      return;
   }
   Node* N = nullptr;
   ListElement x;
   ListElement y;
   for(N = frontDummy; N != nullptr; N = N->next)
   {
      x = N->data;
      int i = 0;
      for(Node* M = N->next; M != nullptr; M = M->next)
      {
         y = M->data;
         i++;
         if(x == y)
         {
            Node* hold = M;
            if(M == backDummy)
            {
               if(M != frontDummy)
               {
                  if(M == beforeCursor)
                  {
                     beforeCursor = M->prev;
                  }
                  backDummy = M->prev;
                  M->prev->next = nullptr;
                  M = M->prev;
               }
               if(M == afterCursor)
               {
                  afterCursor = nullptr;
               }
            }
            else
            {
               M->next->prev = M->prev;
               if(M != frontDummy)
               {
                  if(M == beforeCursor)
                  {
                     beforeCursor = M->prev;
                  }
                  M->prev->next = M->next;
               }
               if(M == afterCursor)
               {
                  afterCursor = M->next;
               }
               M = M->prev; //becuase the loop is going to do a M = M->next so this prevents skipping
            }
            if(i < position())
            {
               pos_cursor--;
            }
            delete hold;
            num_elements--;
         }
      }
   }
}

// concat()
// Returns a new List consisting of the elements of this List, followed by
// the elements of L. The cursor in the returned List will be at postion 0.
List List::concat(const List& L) const
{
   List J;
   Node* N = this->backDummy;
   Node* M = L.backDummy;
   while( M!=nullptr ){
      J.insertAfter(M->data);
      M = M->prev;
   }
   while( N!=nullptr ){
      J.insertAfter(N->data);
      N = N->prev;
   }
   return J;
}

// to_string()
// Returns a string representation of List consisting of a space separated 
// list of data values.
std::string List::to_string() const{
   Node* N = nullptr;
   std::string s = "(";

   for(N = frontDummy; N != nullptr; N = N->next){
      if(N != backDummy)
      {
         s += std::to_string(N->data) + ", ";
      }
      else
      {
         s += std::to_string(N->data) + ")";
      }
      
   }
   return s;
}

// equals()
// Returns true if and only if this is the same sequence as Q.
bool List::equals(const List& L) const{
   bool eq = false;
   Node* N = nullptr;
   Node* M = nullptr;

   eq = ( this->num_elements == L.num_elements );
   N = this->frontDummy;
   M = L.frontDummy;
   while( eq && N!=nullptr){
      eq = (N->data==M->data);
      N = N->next;
      M = M->next;
   }
   return eq;
}


// Overloaded Operators --------------------------------------------------------

// operator<<()
// Inserts string representation of Q, as defined by member function 
// to_string(), into stream.
std::ostream& operator<<( std::ostream& stream,  const List& L ) {
   
   return stream << L.to_string();
}

// operator==()
// Returns true if and only if List A equals List B, as defined by member
// member function equals().
bool operator==(const List& A, const List& B){
   return A.equals(B);
}

// operator=()
// Overwrites the state of this List with state of Q, then returns a reference
// to this List.
List& List::operator=( const List& L ) {
   if( this != &L ){ // not self assignment
      // make a copy of Q
      List temp = L;

      // then swap the copy's fields with fields of this
      std::swap(frontDummy, temp.frontDummy);
      std::swap(backDummy, temp.backDummy);
      std::swap(num_elements, temp.num_elements);
   }

   // return this with the new data installed
   return *this;

   // the copy, if there is one, is deleted upon return
}