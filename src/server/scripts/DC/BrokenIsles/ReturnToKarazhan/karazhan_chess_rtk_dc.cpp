/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Affero General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Return to Karazhan: the game of chess below the Netherspace (map 1651).
 *
 * Ported from LegionCore 7.3.5 (src/server/scripts/Legion/ReturnToKarazhan/karazhan_chess.cpp).
 *
 *   npc_karazhan_chess_king_rtk              creature 115388
 *   npc_karazhan_chess_piece_rtk             creature 115395, 115401, 115402, 115406, 115407
 *
 * DC deltas vs the source:
 *   * The King leads the game: he chooses the piece, the free tile and what burns. In Legion every piece asked the
 *     spell "Move Piece" of the King by itself, and several of them could jump onto one tile.
 *   * The board is not level: every tile takes its height from the floor.
 *   * A tile that burns is an area trigger in Legion. Here it is a ground effect that only shows; after its two seconds
 *     the script hits who still stands on it, once per move.
 *   * Royal Slash, switched off in the source by an endless loop, works: it hits the nine tiles around the King.
 *   * The game also starts when somebody comes close to the King, not only when a piece is attacked: bots leave
 *     creatures alone that do nothing.
 *   * Royalty ends for good after three minutes, so a group cannot fail at this place for want of damage on one piece.
 *   * A wipe puts all pieces back.
 *
 * What a bot has to do: kill the pieces, then hit the King while he is vulnerable.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "return_to_karazhan_dc.h"
#include <array>

using namespace ReturnToKarazhan;

namespace
{
enum ChessSpells
{
    SPELL_ROYALTY                   = 229489,
    SPELL_VULNERABLE                = 229495,
    SPELL_ROYAL_SLASH               = 229429,
    SPELL_ROYAL_SLASH_TILE          = 229426,
    SPELL_ROYAL_SLASH_DAMAGE        = 229427,

    SPELL_KNIGHT_STOMP              = 229298,
    SPELL_KNIGHT_CAST               = 229562,
    SPELL_KNIGHT_TILE               = 229564,
    SPELL_KNIGHT_DAMAGE             = 229563,
    SPELL_BISHOP_LIGHT_CAST         = 229544,
    SPELL_BISHOP_LIGHT_TILE         = 229546,
    SPELL_BISHOP_LIGHT_DAMAGE       = 229545,
    SPELL_BISHOP_DARK_CAST          = 229558,
    SPELL_BISHOP_DARK_TILE          = 229560,
    SPELL_BISHOP_DARK_DAMAGE        = 229559,
    SPELL_ROOK_CAST                 = 229567,
    SPELL_ROOK_TILE                 = 229570,
    SPELL_ROOK_DAMAGE               = 229568,
    SPELL_QUEEN_TILE                = 229392,
    SPELL_QUEEN_DAMAGE              = 229384
};

enum ChessActions
{
    ACTION_GAME_START               = 1,
    ACTION_PIECE_LOST               = 2
};

float const TileSize = 5.9f;
float const BoardX = 3903.1f;                       // centre of the tile 0/0
float const BoardY = -2254.7f;
float const AboveBoard = 790.0f;                    // between the board and the ceiling
int32 const Columns = 7;
int32 const Rows = 6;
float const GameRadius = 60.0f;
float const JumpSpeed = 10.0f;
Position const BoardCenter = { 3920.8f, -2239.9f, 779.0f, 0.0f };

struct Tile
{
    int32 Column = 0;
    int32 Row = 0;

    bool operator==(Tile const& other) const { return Column == other.Column && Row == other.Row; }
    bool OnBoard() const { return Column >= 0 && Column < Columns && Row >= 0 && Row < Rows; }
};

typedef std::vector<Tile> Tiles;

// One kind of piece: how it moves, and what burns afterwards.
struct Piece
{
    uint32 Entry;
    bool Straight;
    bool Diagonal;
    bool Jumps;
    int32 Reach;                                    // tiles that burn in each direction
    uint32 Cast;
    uint32 Burn;
    uint32 Damage;
};

std::array<Piece, 5> const Pieces =
{{
    { NPC_CHESS_QUEEN,        true,  true,  false, 4,
        0,                       SPELL_QUEEN_TILE,        SPELL_QUEEN_DAMAGE },
    { NPC_CHESS_BISHOP_LIGHT, false, true,  false, Columns,
        SPELL_BISHOP_LIGHT_CAST, SPELL_BISHOP_LIGHT_TILE, SPELL_BISHOP_LIGHT_DAMAGE },
    { NPC_CHESS_BISHOP_DARK,  false, true,  false, Columns,
        SPELL_BISHOP_DARK_CAST,  SPELL_BISHOP_DARK_TILE,  SPELL_BISHOP_DARK_DAMAGE },
    { NPC_CHESS_KNIGHT,       false, false, true,  0,
        SPELL_KNIGHT_CAST,       SPELL_KNIGHT_TILE,       SPELL_KNIGHT_DAMAGE },
    { NPC_CHESS_ROOK,         true,  false, false, Columns,
        SPELL_ROOK_CAST,         SPELL_ROOK_TILE,         SPELL_ROOK_DAMAGE }
}};

Piece const* GetPiece(uint32 entry)
{
    for (Piece const& piece : Pieces)
        if (piece.Entry == entry)
            return &piece;
    return nullptr;
}

Tile TileAt(Position const& pos)
{
    Tile tile;
    tile.Column = int32(std::lround((pos.GetPositionX() - BoardX) / TileSize));
    tile.Row = int32(std::lround((pos.GetPositionY() - BoardY) / TileSize));
    return tile;
}

// The nearest tile of the board: the Rook starts beside it.
Tile NearestTile(Position const& pos)
{
    Tile tile = TileAt(pos);
    tile.Column = std::clamp(tile.Column, 0, Columns - 1);
    tile.Row = std::clamp(tile.Row, 0, Rows - 1);
    return tile;
}

// The tiles a piece reaches from here. blocked: other pieces stand in the way (nullptr: nothing stops it).
Tiles ReachedTiles(Piece const& piece, Tile const& from, int32 reach, Tiles const* blocked)
{
    Tiles tiles;
    auto isBlocked = [blocked](Tile const& tile)
    {
        return blocked && std::find(blocked->begin(), blocked->end(), tile) != blocked->end();
    };

    for (int32 column = -2; column <= 2; ++column)
        for (int32 row = -2; row <= 2; ++row)
        {
            if (piece.Jumps)
            {
                Tile const tile = { from.Column + column, from.Row + row };
                if (std::abs(column * row) == 2 && tile.OnBoard() && !isBlocked(tile))
                    tiles.push_back(tile);
                continue;
            }

            if (std::abs(column) > 1 || std::abs(row) > 1 || (!column && !row))
                continue;
            if (column && row ? !piece.Diagonal : !piece.Straight)
                continue;

            for (int32 length = 1; length <= reach; ++length)
            {
                Tile const tile = { from.Column + column * length, from.Row + row * length };
                if (!tile.OnBoard() || isBlocked(tile))
                    break;
                tiles.push_back(tile);
            }
        }

    return tiles;
}
}

struct npc_karazhan_chess_king_rtk : public ScriptedAI
{
    npc_karazhan_chess_king_rtk(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript())
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->SetRegeneratingHealth(false);
    }

    void Reset() override
    {
        scheduler.CancelAll();
        _started = false;
        _royaltyOver = false;
        me->SetReactState(REACT_PASSIVE);
        me->RemoveAurasDueToSpell(SPELL_VULNERABLE);
        DoCastSelf(SPELL_ROYALTY, true);
        scheduler.Schedule(2s, [this](TaskContext context)
        {
            if (HasPlayerClose())
                StartGame();
            else
                context.Repeat(1s);
        });
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        StartGame();
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }      // the game ends in UpdateAI

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_GAME_START:
                StartGame();
                break;
            case ACTION_PIECE_LOST:
                if (_started && !_royaltyOver)
                    LoseRoyalty();
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        scheduler.CancelAll();
        me->RemoveDynObject(SPELL_ROYAL_SLASH_TILE);
        for (ObjectGuid const& guid : _pieces)
            if (Creature* piece = ObjectAccessor::GetCreature(*me, guid))
                piece->DespawnOrUnsummon(2s);
        if (_instance)
            _instance->SetData(DATA_CHESS, DONE);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!_started)
            return;

        _wipeTimer += diff;
        if (_wipeTimer < 1000)
            return;

        _wipeTimer = 0;
        if (IsWipe(me->GetMap(), BoardCenter, GameRadius))
            SetUpBoard();
        else
            KeepFighting();
    }

private:
    bool HasPlayerClose() const
    {
        bool close = false;
        ForEachPlayer(me->GetMap(), [&](Player* player)
        {
            if (me->GetExactDist2d(player) < 20.0f && std::fabs(me->GetPositionZ() - player->GetPositionZ()) < 12.0f)
                close = true;
        });
        return close;
    }

    void StartGame()
    {
        if (_started || !me->IsAlive())
            return;

        _started = true;
        _wipeTimer = 0;
        scheduler.CancelAll();
        CollectPieces();
        DoZoneInCombat();
        for (ObjectGuid const& guid : _pieces)
            if (Creature* piece = ObjectAccessor::GetCreature(*me, guid))
                if (piece->IsAlive() && piece->IsAIEnabled)
                    piece->AI()->DoZoneInCombat();

        scheduler.Schedule(6s, [this](TaskContext context)
        {
            MovePiece();
            context.Repeat(6s);
        }).Schedule(13s, [this](TaskContext context)
        {
            SlashAround();
            context.Repeat(13s);
        }).Schedule(3min, [this](TaskContext /*context*/)
        {
            _royaltyOver = true;
            me->RemoveAurasDueToSpell(SPELL_ROYALTY);
        });
    }

    // The pieces attack nobody themselves, so a fight with them can run out in the middle of the game. A group of bots
    // then finds no enemy any more.
    void KeepFighting()
    {
        std::vector<Creature*> pieces = LivingPieces();
        pieces.push_back(me);
        ForEachPlayer(me->GetMap(), [&](Player* player)
        {
            if (!player->IsWithinDist3d(&BoardCenter, GameRadius))
                return;

            for (Creature* piece : pieces)
                if (!piece->IsInCombatWith(player))
                    piece->EngageWithTarget(player);
        });
    }

    void CollectPieces()
    {
        _pieces.clear();
        for (Piece const& piece : Pieces)
        {
            std::list<Creature*> found;
            GetCreatureListWithEntryInGrid(found, me, piece.Entry, GameRadius);
            for (Creature* creature : found)
                _pieces.push_back(creature->GetGUID());
        }
    }

    std::vector<Creature*> LivingPieces() const
    {
        std::vector<Creature*> pieces;
        for (ObjectGuid const& guid : _pieces)
            if (Creature* piece = ObjectAccessor::GetCreature(*me, guid))
                if (piece->IsAlive())
                    pieces.push_back(piece);
        return pieces;
    }

    void LoseRoyalty()
    {
        me->RemoveAurasDueToSpell(SPELL_ROYALTY);
        DoCastSelf(SPELL_VULNERABLE, true);
        uint32 const loss = ++_losses;
        scheduler.Schedule(20s, [this, loss](TaskContext /*context*/)
        {
            // A second piece fell meanwhile: its own twenty seconds count. Without a court there is no Royalty.
            if (loss == _losses && !_royaltyOver && !LivingPieces().empty())
                DoCastSelf(SPELL_ROYALTY, true);
        });
    }

    Position CenterOf(Tile const& tile) const
    {
        float const x = BoardX + float(tile.Column) * TileSize;
        float const y = BoardY + float(tile.Row) * TileSize;
        float z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, AboveBoard, true, 25.0f);
        if (z <= INVALID_HEIGHT)
            z = me->GetPositionZ();
        return { x, y, z, 0.0f };
    }

    void MovePiece()
    {
        std::vector<Creature*> const pieces = LivingPieces();
        if (pieces.empty())
            return;

        Creature* piece = Acore::Containers::SelectRandomContainerElement(pieces);
        Piece const* kind = GetPiece(piece->GetEntry());
        if (!kind)
            return;

        Tiles taken = { NearestTile(*me) };
        for (Creature* other : pieces)
            if (other != piece)
                taken.push_back(NearestTile(*other));

        Tile const from = NearestTile(*piece);
        Tiles const free = ReachedTiles(*kind, from, 5, &taken);
        Tile const to = free.empty() ? from : Acore::Containers::SelectRandomContainerElement(free);
        Position const pos = CenterOf(to);
        // The tiles burn half a second after the piece has landed.
        Milliseconds const landed = Milliseconds(uint32(piece->GetExactDist(&pos) / JumpSpeed * 1000.0f) + 500);
        piece->GetMotionMaster()->MoveJump(pos, JumpSpeed, JumpSpeed);

        ObjectGuid const guid = piece->GetGUID();
        scheduler.Schedule(landed, [this, guid, to](TaskContext /*context*/)
        {
            BurnTiles(guid, to);
        });
    }

    void BurnTiles(ObjectGuid guid, Tile const& at)
    {
        Creature* piece = ObjectAccessor::GetCreature(*me, guid);
        Piece const* kind = piece ? GetPiece(piece->GetEntry()) : nullptr;
        if (!kind || !piece->IsAlive())
            return;

        if (kind->Jumps)
            piece->CastSpell(piece->GetPositionX(), piece->GetPositionY(), piece->GetPositionZ(), SPELL_KNIGHT_STOMP,
                true);
        if (kind->Cast)
            piece->CastSpell(piece, kind->Cast, true);

        Tiles tiles = ReachedTiles(*kind, at, kind->Reach, nullptr);
        if (!kind->Jumps)
            tiles.push_back(at);
        Burn(piece, std::move(tiles), kind->Burn, kind->Damage);
    }

    void SlashAround()
    {
        if (me->HasUnitState(UNIT_STATE_STUNNED))
            return;

        Tiles tiles;
        Tile const at = NearestTile(*me);
        for (int32 column = -1; column <= 1; ++column)
            for (int32 row = -1; row <= 1; ++row)
            {
                Tile const tile = { at.Column + column, at.Row + row };
                if (tile.OnBoard())
                    tiles.push_back(tile);
            }

        DoCastSelf(SPELL_ROYAL_SLASH);
        Burn(me, std::move(tiles), SPELL_ROYAL_SLASH_TILE, SPELL_ROYAL_SLASH_DAMAGE);
    }

    // The tiles light up; who still stands on one of them two seconds later is hit once.
    void Burn(Creature* caster, Tiles tiles, uint32 show, uint32 damage)
    {
        for (Tile const& tile : tiles)
        {
            Position const pos = CenterOf(tile);
            caster->CastSpell(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), show, true);
        }

        ObjectGuid const guid = caster->GetGUID();
        scheduler.Schedule(2s, [this, guid, damage, tiles = std::move(tiles)](TaskContext /*context*/)
        {
            Creature* source = ObjectAccessor::GetCreature(*me, guid);
            if (!source || !source->IsAlive())
                return;

            ForEachPlayer(me->GetMap(), [&](Player* player)
            {
                if (player->IsWithinDist3d(&BoardCenter, GameRadius) &&
                    std::find(tiles.begin(), tiles.end(), TileAt(*player)) != tiles.end())
                    HitWithSpell(source, player, damage);
            });
        });
    }

    // Everybody is dead or gone: all pieces stand where they stood.
    void SetUpBoard()
    {
        for (ObjectGuid const& guid : _pieces)
            if (Creature* piece = ObjectAccessor::GetCreature(*me, guid))
            {
                piece->CombatStop(true);
                piece->GetThreatMgr().ClearAllThreat();
                if (!piece->IsAlive())
                    piece->Respawn(true);
                piece->SetFullHealth();
                Position const home = piece->GetHomePosition();
                piece->NearTeleportTo(home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(),
                    home.GetOrientation());
            }

        me->CombatStop(true);
        me->GetThreatMgr().ClearAllThreat();
        me->SetFullHealth();
        Reset();
    }

    InstanceScript* _instance;
    GuidVector _pieces;
    bool _started = false;
    bool _royaltyOver = false;
    uint32 _losses = 0;
    uint32 _wipeTimer = 0;
};

struct npc_karazhan_chess_piece_rtk : public ScriptedAI
{
    npc_karazhan_chess_piece_rtk(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetCombatMovement(false);
        me->SetRegeneratingHealth(false);
    }

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }      // the King puts the pieces back

    void JustEngagedWith(Unit* /*who*/) override
    {
        TellKing(ACTION_GAME_START);
    }

    void JustDied(Unit* /*killer*/) override
    {
        TellKing(ACTION_PIECE_LOST);
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    void TellKing(int32 action)
    {
        SendAction(me->FindNearestCreature(NPC_CHESS_KING, GameRadius), action);
    }
};

void AddSC_karazhan_chess_rtk_dc()
{
    RegisterRTKCreatureAI(npc_karazhan_chess_king_rtk);
    RegisterRTKCreatureAI(npc_karazhan_chess_piece_rtk);
}
